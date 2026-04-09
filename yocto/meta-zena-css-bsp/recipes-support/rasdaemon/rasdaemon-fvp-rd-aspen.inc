#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT


# Allow this layer to ship additional rasdaemon assets.
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SRC_URI:append = " \
    file://0001-rasdaemon-prefer-tracefs-when-available.patch \
    file://0002-README-update-README-and-NEWS-with-new-lookup-order.patch \
"

# Build rasdaemon with support for decoding Arm-specific RAS records so that
# user-space logging on RD-Aspen captures injected events correctly. The Arm
# handler relies on helpers provided by the "non-standard" option, so enable it
# as well to satisfy link-time dependencies.
PACKAGECONFIG:append = " arm non-standard"
