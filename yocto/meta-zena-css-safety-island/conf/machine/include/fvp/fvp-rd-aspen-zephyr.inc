#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Safety Island Zephyr defaults.
# This file is included (via conf/machine/include/fvp/fvp-rd-aspen-extras.inc)
# only when the distro enables Zephyr (DISTRO_FEATURES contains "zephyr"),
# i.e. sw-ref-stack baremetal + virtualization builds.

PREFERRED_VERSION_zephyr-kernel = "4.1.0"
ZEPHYR_INHERIT_CLASSES:append = " zephyr-arm-safety-island"
ZEPHYR_TOOLCHAIN_VARIANT = "zephyr"

SAFETY_ISLAND_CL1_RECIPE ??= "zephyr-app-si-cl1"
SAFETY_ISLAND_CL1_IMAGE ??= "${SAFETY_ISLAND_CL1_RECIPE}"
