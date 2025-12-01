#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Machine specific configurations
MACHINE_EXTRAS_OPTEE_OS_REQUIRE ?= ""
MACHINE_EXTRAS_OPTEE_OS_REQUIRE:fvp-rd-aspen = "optee-os-fvp-rd-aspen.inc"

require ${MACHINE_EXTRAS_OPTEE_OS_REQUIRE}
