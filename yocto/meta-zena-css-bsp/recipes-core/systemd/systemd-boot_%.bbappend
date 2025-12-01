#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

UEFI_SECURE_BOOT ?= "0"

require ${@oe.utils.vartrue("UEFI_SECURE_BOOT", "systemd-boot-uefi-secure-boot.inc", "", d)}
