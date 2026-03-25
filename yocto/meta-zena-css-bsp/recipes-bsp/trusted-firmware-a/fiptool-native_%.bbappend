#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

MACHINE_EXTRAS_FIP_TOOL_REQUIRE ?= ""
MACHINE_EXTRAS_FIP_TOOL_REQUIRE:x86-64 = "fiptool-native-fvp-rd-aspen.inc"
MACHINE_EXTRAS_FIP_TOOL_REQUIRE:aarch64 = "fiptool-native-fvp-rd-aspen.inc"

require ${MACHINE_EXTRAS_FIP_TOOL_REQUIRE}
