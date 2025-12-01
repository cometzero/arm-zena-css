#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

from oeqa.runtime.case import OERuntimeTestCase


class TftfTest(OERuntimeTestCase):
    def setUp(self):
        super().setUp()
        self.console = self.target.DEFAULT_CONSOLE

    def test_tftf(self):
        self.target.transition('on')

        self.target.expect(self.console,
                           r'Tests Failed  : 0',
                           timeout=60)

        self.target.transition('off')
