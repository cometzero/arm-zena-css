#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require ${@bb.utils.contains('DISTRO_FEATURES', 'zephyr', \
    'conf/machine/include/fvp/fvp-rd-aspen-zephyr.inc', '', d)}
