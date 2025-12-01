#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

BASE_FILES_ARM_BSP_EXTRAS_REQUIRE ?= ""
BASE_FILES_ARM_BSP_EXTRAS_REQUIRE:fvp-rd-aspen = "base-files-yocto-fvp-rd-aspen.inc"

require ${BASE_FILES_ARM_BSP_EXTRAS_REQUIRE}
