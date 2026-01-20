#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

LINUX_VERSION = "${@oe.utils.trim_version("${PREFERRED_VERSION_${PREFERRED_PROVIDER_virtual/kernel}}")}"
# nooelint: oelint.file.includenotfound
include kern-tools-native-linux-${LINUX_VERSION}.inc
