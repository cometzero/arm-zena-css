#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited
# and/or its affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

import re
import time
import pexpect


class ScpCliUtils:
    """
    SCP Debugger CLI utility class.

    Provides helpers to interact with the SCP CLI:
      - Clear old console logs
      - Enter or exit CLI
      - Wait for expected patterns
    """

    TIMEOUT = 120

    def enter_cli(self, target, console):
        """Enter SCP CLI by sending Ctrl+E and waiting for prompt."""
        try:
            target.sendcontrol(console, "e")
            idx = target.expect(
                console,
                [r"\[CLI_DEBUGGER_MODULE\]\s+Entering CLI", r">"],
                timeout=self.TIMEOUT,
            )
            if idx == 0:
                target.expect(console, r">", timeout=self.TIMEOUT)
        except (pexpect.TIMEOUT, pexpect.EOF) as err:
            raise AssertionError(
                f"Timeout: Failed to enter SCP CLI on '{console}'."
            ) from err

    def exit_cli(self, target, console):
        """Exit SCP CLI with Ctrl+D and confirm exit banner."""
        try:
            target.sendcontrol(console, "d")
            target.expect(
                console,
                r"\[CLI_DEBUGGER_MODULE\]\s+Exiting CLI",
                timeout=self.TIMEOUT,
            )
        except (pexpect.TIMEOUT, pexpect.EOF):
            raise AssertionError(
                f"Timeout: Failed to detect CLI exit marker for "
                f"'{console}'."
            )

    def wait_for_pattern(self, target, console, pattern):
        """Wait for a specific pattern on the SCP console."""
        try:
            target.expect(console, pattern, timeout=self.TIMEOUT)
        except (pexpect.TIMEOUT, pexpect.EOF) as err:
            raise AssertionError(
                f"Timeout/EOF while waiting for pattern '{pattern}' "
                f"on '{console}'."
            ) from err


class ScpTestUtils:
    """
    Reusable SCP test helpers.
    """

    TEST_RESULT_RE = (
        r"(?P<file>.+?):(?P<line>\d+):"
        r"(?P<name>[^:]+):(?P<status>PASS|FAIL|IGNORE)"
    )

    def capture_logs(self, target, test_name):
        """
        Capture logs from the SCP console between the integration
        test Start/End markers for the given test name.
        """
        start = (
            rf"\[INTEGRATION_TEST\]\s+Start:\s*"
            rf"{re.escape(test_name)}"
        )
        end = (
            rf"\[INTEGRATION_TEST\]\s+End:\s*"
            rf"{re.escape(test_name)}"
        )

        try:
            self.wait_for_pattern(target, self.console, start)
            self.wait_for_pattern(target, self.console, end)

            data = target.before(self.console)

            if hasattr(data, "decode"):
                logs = data.decode(errors="ignore")
            else:
                logs = str(data)

            return logs

        except Exception as err:  # pylint: disable=broad-except
            self.logger.error(f"Exception in capture_logs: {err}")
            raise

    def _parse_overall_summary(self, text, test_name):
        """
        Parse the overall summary line using SUMMARY_RE
        provided by the test class.

        Expected format (example):
          "<total> Tests <failures> Failures <ignored> Ignored"
        """
        match = re.search(self.SUMMARY_RE, text)
        if not match:
            raise AssertionError(
                f"{test_name}: Missing overall summary line"
            )

        total = int(match.group("total"))
        failures = int(match.group("failures"))
        ignored = int(match.group("ignored"))
        passed = total - failures - ignored

        return total, failures, ignored, passed

    def _parse_test_results(self, text):
        """
        Extract per-test results (PASS / FAIL / IGNORE)
        from the captured log text.
        """
        results = []

        for match in re.finditer(self.TEST_RESULT_RE, text):
            results.append(
                {
                    "name": match.group("name"),
                    "status": match.group("status"),
                }
            )

        return results

    def _category_from_name(self, name):
        """
        Derive a logical test category from the UNITY test name.

        Generic rules for categorization:
          - Names ending with "<kind>_fmu" => "<KIND>_FMU"
          - Names ending with "<kind>_ssu" => "<KIND>_SSU"
          - If "fmu" appears anywhere (but no explicit "<kind>_fmu"
            pattern matched), group as generic "FMU".
          - If "ssu" appears anywhere (but no explicit "<kind>_ssu"
            pattern matched), group as generic "SSU".
          - Otherwise => "OTHER".
        """
        lname = name.lower()

        # Explicit "<kind>_(fmu|ssu)" suffix
        # e.g. ni710ae_fmu, gic_fmu, cluster_ssu.
        match = re.search(r"([a-z0-9]+)_(fmu|ssu)$", lname)
        if match:
            kind = match.group(1).upper()
            role = match.group(2).upper()
            return f"{kind}_{role}"

        if "fmu" in lname:
            return "FMU"

        if "ssu" in lname:
            return "SSU"

        return "OTHER"

    def _group_by_category(self, test_results):
        """
        Aggregate per-test results into categories.

        Each category entry has:
          {
            "total":   int,
            "passed":  int,
            "failed":  int,
            "ignored": int,
            "tests":   [ { "name": ..., "status": ... }, ... ],
          }
        """
        cats = {}

        for result in test_results:
            cat = self._category_from_name(result["name"])
            agg = cats.setdefault(
                cat,
                {
                    "total": 0,
                    "passed": 0,
                    "failed": 0,
                    "ignored": 0,
                    "tests": [],
                },
            )

            agg["total"] += 1

            status = result["status"]
            if status == "FAIL":
                agg["failed"] += 1
            elif status == "IGNORE":
                agg["ignored"] += 1
            else:
                agg["passed"] += 1

            agg["tests"].append(result)

        return cats

    def _log_category_summary(self, cat, agg):
        """
        Log per-category summary.
        """
        self.logger.debug(
            "\n====================\n"
            f"Test summary - {cat} :\n"
            "===================="
        )
        self.logger.debug(
            f"Total tests executed - {agg['total']}\n"
            f"Total tests passing - {agg['passed']}\n"
            f"Total tests failed - {agg['failed']}\n"
            f"Total tests ignored - {agg['ignored']}\n"
        )

    def _log_category_results(self, agg):
        """
        Log per-test results for a single category, with
        explicit 'pass' / 'fail' / 'ignore'.
        """
        self.logger.debug("\nTest results :\n-------------------")
        for test in agg["tests"]:
            status = test["status"]
            if status == "FAIL":
                result = "fail"
            elif status == "IGNORE":
                result = "ignore"
            else:
                result = "pass"

            self.logger.debug(f"{test['name']} - {result}")

    def _log_overall_summary(self, summary):
        """
        Log overall test summary.
        """
        self.logger.debug(
            "\n===========\nOverall :\n===========\n"
            f"Total tests executed - {summary['total']}\n"
            f"Total tests passing - {summary['passed']}\n"
            f"Total tests failed - {summary['failures']}\n"
            f"Total tests ignored - {summary['ignored']}\n"
        )

    def summarize_results(self, text, test_name):
        """
        Parse the logs, generate summary and print grouped results.
        Fails the OEQA test if any test failed or was ignored.
        """
        if not re.search(r"\bOK\b", text):
            raise AssertionError(f"{test_name}: Missing OK marker")

        (
            overall_total,
            overall_failures,
            overall_ignored,
            overall_passed,
        ) = self._parse_overall_summary(text, test_name)

        test_results = self._parse_test_results(text)
        categories = self._group_by_category(test_results)

        for cat in sorted(categories.keys()):
            agg = categories[cat]
            self._log_category_summary(cat, agg)
            self._log_category_results(agg)

        overall_summary = {
            "total": overall_total,
            "passed": overall_passed,
            "failures": overall_failures,
            "ignored": overall_ignored,
        }
        self._log_overall_summary(overall_summary)

        if overall_failures > 0 or overall_ignored > 0:
            raise AssertionError(
                f"{test_name}: One or more tests failed or were ignored"
            )

    def run_test(self, test_name):
        """
        Common helper to run the integration tests via SCP CLI,
        capture its logs and summarize results.
        """
        self.logger.debug(f"Running test: '{test_name}'")

        self.drain_console_to_tail(self.target, self.console)
        self.enter_cli(self.target, self.console)

        self.target.sendline(self.console, f"test {test_name}")

        time.sleep(2)
        self.exit_cli(self.target, self.console)

        logs = self.capture_logs(self.target, test_name)
        self.summarize_results(logs, test_name)

        self.logger.debug(f"Completed test: '{test_name}'")
