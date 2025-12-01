#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

MACHINE_EXTRAS_U-BOOT_REQUIRE ?= ""
MACHINE_EXTRAS_U-BOOT_REQUIRE:fvp-rd-aspen = "u-boot-fvp-rd-aspen.inc"

require ${MACHINE_EXTRAS_U-BOOT_REQUIRE}

UEFI_SECURE_BOOT ?= "0"

require ${@oe.utils.vartrue("UEFI_SECURE_BOOT", "u-boot-uefi-secure-boot.inc", "", d)}
