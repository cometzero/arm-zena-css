#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

from oeqa.runtime.case import OERuntimeTestCase
from oeqa.core.decorator.depends import OETestDepends


class SafetyDiagnosticsTestSSUFMU(OERuntimeTestCase):
    def setUp(self):
        super().setUp()
        self.console = 'scp'

    def scp_debug_cli(self, test_command, timeout=60):
        # Send 'ctrl+e' to enter the console
        self.target.sendcontrol(self.console, 'e')
        self.target.expect(self.console, r'>', timeout=timeout)
        self.target.sendline(self.console, f'test {test_command}')
        self.target.expect(self.console, r'>', timeout=timeout)
        # Send 'ctrl+d' to exit the console
        self.target.sendcontrol(self.console, 'd')
        self.target.expect(self.console, r'0 Failures', timeout=timeout)

    @OETestDepends(['test_10_linuxboot.LinuxBootTest.test_linux_boot'])
    def test_safety_island_ssu(self):
        self.scp_debug_cli('ssu', timeout=60)

    @OETestDepends([
     'test_10_safetydiagnostics_ssu_fmu.'
     'SafetyDiagnosticsTestSSUFMU.test_safety_island_ssu'
    ])
    def test_safety_island_fmu(self):
        self.scp_debug_cli('fmu', timeout=60)
