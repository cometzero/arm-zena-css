#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

SUMMARY = "MCUboot's image signing and key management tool TF-M branch"

LICENSE = "Apache-2.0"
LIC_FILES_CHKSUM = "file://LICENSE;md5=b6ee33f1d12a5e6ee3de1e82fb51eeb8"

SRC_URI = "git://github.com/mcu-tools/mcuboot.git;protocol=https;branch=tfm-2.3.0"
SRCREV = "3f229571c5aa574f46773921943b61505549bfd9"

S = "${UNPACKDIR}/git"

inherit setuptools3
SETUPTOOLS_SETUP_PATH = "${S}/scripts"

RDEPENDS:${PN} = "python3-cbor2 python3-click python3-cryptography python3-intelhex"

BBCLASSEXTEND = "native"
