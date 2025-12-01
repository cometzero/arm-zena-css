#
# SPDX-FileCopyrightText: <text>Copyright 2023-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

LINUX_ARM_BSP_EXTRAS_REQUIRE ?= ""
LINUX_ARM_BSP_EXTRAS_REQUIRE:fvp-rd-aspen = "linux-yocto-fvp-rd-aspen.inc"

require ${LINUX_ARM_BSP_EXTRAS_REQUIRE}

UEFI_SECURE_BOOT ?= "0"

require ${@oe.utils.vartrue("UEFI_SECURE_BOOT", "linux-yocto-uefi-secure-boot.inc", "", d)}
