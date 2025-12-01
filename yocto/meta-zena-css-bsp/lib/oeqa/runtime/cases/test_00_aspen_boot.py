#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

from oeqa.core.decorator.data import skipIfNotInDataVar
from oeqa.core.decorator.depends import OETestDepends
from oeqa.runtime.case import OERuntimeTestCase


class AspenBootTest(OERuntimeTestCase):
    def setUp(self):
        super().setUp()
        self.console = self.target.DEFAULT_CONSOLE

    def test_scp(self):
        self.target.transition('on')

        self.target.expect('scp',
                           r'SSU initialized',
                           timeout=120)
        self.target.expect('scp',
                           r'\[CMN_CYPRUS\] Done',
                           timeout=120)
        self.target.expect(
            'scp',
            r'\[SI0_PLATFORM\] SCP started',
            timeout=120)
        self.target.expect('scp',
                           r'\[FWK\] Module initialization complete!',
                           timeout=120)

    @skipIfNotInDataVar('RD_ASPEN_VARIANT', 'cfg2',
                        'requires RD_ASPEN_VARIANT=cfg2 (CL1 present)')
    @OETestDepends(['test_00_aspen_boot.AspenBootTest.test_scp'])
    def test_safety_island_cl1(self):
        self.target.expect("safety_island_c1",
                           r'Hello World', timeout=120)

    def test_uboot_boot(self):
        """
        Wait for U-Boot message in the logs.
        This method monitors the console output for the expected
        U-Boot message within a defined timeout period,
        ensuring the uboot bootloader has successfully initialized.
        """
        self.target.expect(self.console, r'U-Boot',
                           timeout=120)
        # Validate user gets an option to enter uboot
        self.target.expect(self.console,
                           r'Hit any key to stop autoboot:',
                           timeout=120)
