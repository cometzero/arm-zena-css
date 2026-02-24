#
# SPDX-FileCopyrightText: <text>Copyright 2023-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# nooelint: oelint.vars.outofcontext
FILESEXTRAPATHS:prepend:fvp-rd-aspen := "${THISDIR}/files/fvp-rd-aspen/psa-apitest:"

DEPENDS:append:fvp-rd-aspen = " libpsats"

include ts-arm-platforms-extras.inc

# nooelint: oelint.append.protvars.PV
PV:fvp-rd-aspen = "v24.03_API1.6_CRYPTO_1.1.0"

SRC_URI:append:fvp-rd-aspen = " \
    file://0001-corstone1000-port-crypto-config.patch;patchdir=../psatest \
    file://0002-corstone1000-Disable-obsolete-algorithms.patch;patchdir=../psatest \
    file://0003-corstone1000-Disable-SHA512-384.patch;patchdir=../psatest \
    file://0004-rdaspen-Remove-RSA-support.patch;patchdir=../psatest \
    file://0005-rdaspen-Skip-failing-psa-crypto-tests.patch;patchdir=../psatest \
    "

# nooelint: oelint.append.protvars.SRCREV
SRCREV_psatest:fvp-rd-aspen = "b3ab8b598326fe704c2583a7e97d0cb9a5b8ae8a"

RDEPENDS:${PN}:append:fvp-rd-aspen = " libpsats"
