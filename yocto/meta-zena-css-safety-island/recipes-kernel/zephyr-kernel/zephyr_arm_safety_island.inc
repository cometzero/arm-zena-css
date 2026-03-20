#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# nooelint: oelint.vars.outofcontext oelint.vars.fileextrapaths
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

# /* cSpell:disable */
SRC_URI_ZEPHYR_EXTRA_PATCHES ?= "\
    file://zephyr/0001-soc-fvp_aemv8r-Flash-mpu-region-can-t-be-set-in-case.patch;patchdir=zephyr \
    file://zephyr/0002-soc-fvp_aemv8r-Support-CRC-patcher-for-image.patch;patchdir=zephyr \
    file://zephyr/0003-net-vlan-Avoid-printf-modifier-issue-with-size_t-var.patch;patchdir=zephyr \
    file://zephyr/0004-net-ethernet-Guard-against-NULL-main-interface.patch;patchdir=zephyr \
    file://zephyr/0005-net-core-Do-IPv4-6-packet-checks-only-for-those-pack.patch;patchdir=zephyr \
    file://zephyr/0006-net-lib-zperf-fix-internal-UDP-header-definition.patch;patchdir=zephyr \
    file://zephyr/0007-net-zperf-count-first-UDP-packet-on-session-start.patch;patchdir=zephyr \
    "
# /* cSpell:enable */

LIC_FILES_CHKSUM = "file://zephyr/LICENSE;md5=fa818a259cbed7ce8bc2a22d35a464fc"

SRC_URI:append = " ${SRC_URI_ZEPHYR_EXTRA_PATCHES}"

ZEPHYR_SAFETY_ISLAND_MODULE = "${ARM_ZENA_CSS_REPO_DIRECTORY}/components/safety_island/zephyr/src"

# nooelint: oelint.vars.inconspaces
ZEPHYR_MODULES:append = "${ZEPHYR_SAFETY_ISLAND_MODULE}\;"
do_configure[file-checksums] += "${ZEPHYR_SAFETY_ISLAND_MODULE}:True"
