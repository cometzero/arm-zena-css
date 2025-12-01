#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

from oeqa.runtime.case import OERuntimeTestCase


class AspenSystemdBootTest(OERuntimeTestCase):
    def setUp(self):
        super().setUp()
        self.console = self.target.DEFAULT_CONSOLE

    def test_systemd_boot_message(self):
        """
          This test ensures that the Aspen platform is using the UEFI boot
          manager, systemd-boot. It verifies that the boot message contains
          the string 'Boot in' to confirm systemd-boot is being used.
        """
        self.target.expect(self.console, 'Boot in ', timeout=120)

        # Verify that the EFI stub logs the Linux kernel boot process.
        self.target.expect(self.console, 'EFI stub: Booting Linux Kernel..',
                           timeout=120)
