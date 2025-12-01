#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

do_install:append() {
    # Enable cursor in Linux terminal
    echo 'echo -e "\e[?25h"' >> ${D}${sysconfdir}/profile
}