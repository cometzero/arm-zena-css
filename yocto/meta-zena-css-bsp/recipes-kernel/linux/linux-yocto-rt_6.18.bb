#
# Based on: https://git.openembedded.org/openembedded-core/tree/meta/recipes-kernel/linux/linux-yocto-rt_6.18.bb
# In open-source project: openembedded-core
#
# Original file: SPDX-FileCopyrightText: <text>Copyright (c) 2026
# OpenEmbedded contributors</text>
# Modifications: SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited
# and/or its affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

KBRANCH ?= "v6.18/standard/preempt-rt/base"

require recipes-kernel/linux/linux-yocto.inc

LIC_FILES_CHKSUM = "file://COPYING;md5=6bc538ed5bd9a7fc9398086aedcd7e46"

PV = "${LINUX_VERSION}+git"

SRC_URI = "git://git.yoctoproject.org/linux-yocto.git;branch=${KBRANCH};name=machine;protocol=https \
           git://git.yoctoproject.org/yocto-kernel-cache;type=kmeta;name=meta;branch=yocto-6.18;destsuffix=${KMETA};protocol=https"

SRCREV_machine ?= "878f4a23dbbd21b2eaa97cd82be39db3131f26e3"
SRCREV_meta ?= "d8bded29848649b362d0376692bd86a5f6ebc7e0"

LINUX_VERSION ?= "6.18.5"

COMPATIBLE_MACHINE = "^$"

KMETA = "kernel-meta"
KCONF_BSP_AUDIT_LEVEL = "1"

LINUX_KERNEL_TYPE = "preempt-rt"
