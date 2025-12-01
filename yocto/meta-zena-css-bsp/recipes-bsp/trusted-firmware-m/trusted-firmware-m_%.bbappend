#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Machine specific configurations

MACHINE_TFM_REQUIRE ?= ""
MACHINE_TFM_REQUIRE:fvp-rd-aspen = "trusted-firmware-m-fvp-rd-aspen.inc"

require ${MACHINE_TFM_REQUIRE}
