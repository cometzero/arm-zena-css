#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

inherit pv_tracker

require recipes-kernel/zephyr-kernel/zephyr-sample.inc
require recipes-kernel/zephyr-kernel/zephyr_arm_safety_island.inc
ZEPHYR_SRC_DIR = "${ZEPHYR_SAFETY_ISLAND_MODULE}/apps/sample"
