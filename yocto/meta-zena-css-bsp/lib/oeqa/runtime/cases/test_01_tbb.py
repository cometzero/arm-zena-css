#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

import os
import re
import subprocess

from oeqa.runtime.case import OERuntimeTestCase


class TrustedBoardBootTest(OERuntimeTestCase):
    """
    OEQA Runtime Test for Trusted Board Boot (TBB) Negative Test.

    This test modifies the BL31 image in ap-flash-image.img to simulate
    secure boot authentication failure and checks that TF-A logs reflect it.

    NOTE:
    Due to image compression and the lack of a recovery mechanism for the
    corrupted image, this test must currently be executed standalone,
    rather than as part of a larger test sequence.
    """

    # --- Test Parameters ---------------------------------------------------
    # Start offset of the FIP inside ap-flash-image.img
    FIP_START_OFFSET = int(os.environ.get("FIP_START_OFFSET", "0x7000"), 16)

    # Where to flip bytes relative to the start of BL31 within the FIP
    TAMPER_DELTA = 0x400
    # -----------------------------------------------------------------------

    # Secure UART (e.g., terminal_sec_uart)
    console = 'tf-a'

    def test_tbb_authentication_failure_after_tampering(self):
        fiptool, fip_bin, flash_image = self._resolve_image_paths()
        offset = self._get_bl31_offset(fiptool, fip_bin)
        self._tamper_flash_image(flash_image, offset)
        self._boot_and_verify_failure()

    def _resolve_image_paths(self):
        """
        Resolve paths:
          - fiptool from components sysroot (fiptool-native)
          - fip_with_bl2.bin and ap-flash-image.img from DEPLOY_DIR_IMAGE
        """
        deploy_dir = self.tc.td["DEPLOY_DIR_IMAGE"]
        components_dir = self.tc.td["COMPONENTS_DIR"]
        build_arch = self.tc.td["BUILD_ARCH"]

        # fiptool path from components sysroot
        fiptool = os.path.join(
            components_dir,
            build_arch,
            "fiptool-native",
            "usr", "bin", "fiptool"
        )

        # Assert fiptool is present; fail the test otherwise
        self.assertTrue(
            os.path.exists(fiptool),
            f"[ERROR] fiptool not found: {fiptool}"
        )

        fip_bin = os.path.join(deploy_dir, "fip_with_bl2.bin")
        flash_image = os.path.join(deploy_dir, "ap-flash-image.img")

        self.assertTrue(
            os.path.exists(fip_bin),
            f"[ERROR] FIP binary not found: {fip_bin}"
        )
        self.assertTrue(
            os.path.exists(flash_image),
            f"[ERROR] Flash image not found: {flash_image}"
        )

        return fiptool, fip_bin, flash_image

    def _get_bl31_offset(self, fiptool, fip_bin):
        """
        Return the BL31 offset within the FIP.
        """
        try:
            out = subprocess.check_output(
                [fiptool, "info", fip_bin],
                text=True,
            )
        except subprocess.CalledProcessError as e:
            self.fail(f"[ERROR] Failed to run fiptool: {e}")

        offset = self._extract_bl31_offset(out)
        if offset is None:
            self.fail("[ERROR] BL31 offset not found in FIP layout")

        self.logger.info("[INFO] BL31 offset found in FIP: 0x%x", offset)
        return offset

    def _extract_bl31_offset(self, fip_info: str):
        """
        Parse fiptool 'info' output and return BL31 offset as int,
        or None if not found.
        """
        # Match any line mentioning BL31 and capture hex after "offset="
        m = re.search(r"BL31.*offset=0x([0-9a-fA-F]+)", fip_info)
        if not m:
            return None
        try:
            return int(m.group(1), 16)
        except ValueError:
            return None

    def _tamper_flash_image(
        self, image_path: str, bl31_offset_in_fip: int
    ) -> None:
        """
        Tamper the AP flash image by flipping bit 0 of the byte at:
          absolute_offset = FIP_START_OFFSET + bl31_offset_in_fip
                            + TAMPER_DELTA
        """
        absolute_offset = (
            self.FIP_START_OFFSET + bl31_offset_in_fip + self.TAMPER_DELTA
        )

        try:
            with open(image_path, "r+b") as f:
                # Seek and read the current byte
                f.seek(absolute_offset)
                original_byte = f.read(1)
                if not original_byte:
                    self.fail(
                        f"[ERROR] Could not read byte at "
                        f"offset 0x{absolute_offset:x}"
                    )

                # Flip bit 0
                tampered_byte = bytes([original_byte[0] ^ 0x01])

                # Write back the modified byte
                f.seek(absolute_offset)
                f.write(tampered_byte)

            self.logger.info(
                "[INFO] Tampered image at offset 0x%x: "
                "original=0x%02x tampered=0x%02x",
                absolute_offset, original_byte[0], tampered_byte[0]
            )
        except Exception as e:
            self.fail(f"[ERROR] Failed to tamper image: {e}")

    def _boot_and_verify_failure(self):
        """Boot FVP and assert secure boot/authentication fails as expected"""
        self.logger.info("[INFO] Boot platform to verify secure boot failure")
        self.target.transition('on')

        try:
            # Look for BL2 error (must appear, else the tamper didn’t work)
            self.target.expect(
                self.console,
                r'ERROR:\s+BL2:\s+Failed to load image id\s+3\s+\(-80\)',
                timeout=30,
            )
            self.logger.info("[INFO] Image tampering in BL31 detected")

            # Final check to ensure that we didn't proceed to normal world
            self.assertNotIn(
                b"I/TC: Primary CPU switching to normal world boot",
                self.target.before(self.console),
                msg="[FAIL] Unexpected boot continuation — "
                    "secure boot failure not enforced.",
            )
        finally:
            # Always shut down FVP, even if expectations fail
            self.logger.info("[INFO] Shutting down FVP after test completion")
            self.target.transition('off')
