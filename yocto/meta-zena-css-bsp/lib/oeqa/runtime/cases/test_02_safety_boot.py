#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

from oeqa.runtime.case import OERuntimeTestCase


class TestSafetyBoot(OERuntimeTestCase):

    def setUp(self):
        super().setUp()
        self.rse_console = 'rse'

    def test_lbist(self):
        """
        Test to validate LBIST
        """
        self.target.expect(self.rse_console,
                           r'\[INF\] BL2: SI LBIST happens here',
                           timeout=60)

    def test_mbist(self):
        """
        Test to validate MBIST
        """
        self.target.expect(self.rse_console,
                           r'\[INF\] BL2: SI MBIST happens here',
                           timeout=60)
