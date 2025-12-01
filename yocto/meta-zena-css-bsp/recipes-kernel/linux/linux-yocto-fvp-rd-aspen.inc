#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}:"
SRC_URI_EXTRAS_KMETA = "file://arm-platforms-extra-kmeta;type=kmeta;name=arm-platforms-extra-kmeta;destsuffix=arm-platforms-extra-kmeta"
SRC_URI:append = " ${SRC_URI_EXTRAS_KMETA}"

COMPATIBLE_MACHINE = "fvp-rd-aspen"

LINUX_VERSION = "6.12.30"
KBRANCH = "v6.12/standard/base"
SRCREV_machine = "0898369ce44f92eba60ae9bf0013bc4338ce840e"

KBRANCH:preempt-rt = "v6.12/standard/preempt-rt/base"
SRCREV_machine:preempt-rt = "02092ef333fa4503bc6da5f7d1f1eda2dee9c9d7"
