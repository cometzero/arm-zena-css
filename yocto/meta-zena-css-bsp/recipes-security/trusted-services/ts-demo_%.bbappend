#
# SPDX-FileCopyrightText: <text>Copyright 2023-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

DEPENDS:append:fvp-rd-aspen = " libpsats"
RDEPENDS:${PN}:append:fvp-rd-aspen = " libpsats"

require ts-arm-platforms-extras.inc
