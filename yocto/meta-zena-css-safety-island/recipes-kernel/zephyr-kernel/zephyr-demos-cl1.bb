# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

SUMMARY = "Zephyr application for Safety Island Cluster 1"
DESCRIPTION = "This recipe sets up a Zephyr application for \
Safety Island Cluster 1. \
Supporting Features: \
1. HIPC: Heterogeneous inter-processor communication \
2. PFDI: This feature is used to validate CPU functionality"

HOMEPAGE = "https://arm-auto-solutions.docs.arm.com/"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://license.rst;md5=e805dc5353977631b7881c7705a6c04a"

require recipes-kernel/zephyr-kernel/zephyr-app-si.inc
require recipes-kernel/zephyr-kernel/zephyr-hipc.inc
require recipes-kernel/zephyr-kernel/zephyr-zperf.inc
require recipes-kernel/zephyr-kernel/zephyr-pfdi.inc

ZEPHYR_BOARD = "${MACHINE}_safety_island_c1"

EXTRA_OECMAKE:append = "\
    -DDTC_OVERLAY_FILE='${OVERLAY_HIPC}.overlay' \
    -DOVERLAY_CONFIG='${OVERLAY_HIPC}.conf;${OVERLAY_ZPERF}.conf;${OVERLAY_PFDI}.conf' \
"
