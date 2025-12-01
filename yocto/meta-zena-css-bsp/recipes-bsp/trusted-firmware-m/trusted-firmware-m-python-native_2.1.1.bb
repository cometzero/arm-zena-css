#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

SUMMARY = "Trusted Firmware-M Python packages"
DESCRIPTION = "Install the Python packages provided by Trusted Firmware-M."

require recipes-bsp/trusted-firmware-m/trusted-firmware-m-${PV}-src.inc

MACHINE_SRC_REQUIRE ?= ""
MACHINE_SRC_REQUIRE:native-fvp-rd-aspen = "trusted-firmware-m-fvp-rd-aspen-src.inc"
require ${MACHINE_SRC_REQUIRE}

inherit python_setuptools_build_meta native
