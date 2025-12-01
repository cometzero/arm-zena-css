#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

MACHINE_EXTRAS_TFTF_REQUIRE ?= ""
MACHINE_EXTRAS_TFTF_REQUIRE:fvp-rd-aspen = "tf-a-tests-fvp-rd-aspen.inc"

require ${MACHINE_EXTRAS_TFTF_REQUIRE}

