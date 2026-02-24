#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

SUMMARY = "Arm SystemReady Scripts"
DESCRIPTION = "A collection of scripts to help with SystemReady compliance testing."
HOMEPAGE = "https://gitlab.arm.com/systemready/systemready-scripts"
LICENSE = "BSD-3-Clause"
LIC_FILES_CHKSUM = "file://LICENSE;md5=85b7d439a311c22626c2e3f05daf628e"

require common/arm-systemready-version.inc

PV = "${PV_ACS}"

# cSpell:disable
SRC_URI = "git://git.gitlab.arm.com/systemready/systemready-scripts.git;protocol=https;nobranch=1"
# cSpell:enable

SRCREV = "41d96ceb693b22f6226b22e2e9f610e8c3d5098e"

S = "${UNPACKDIR}/git"

inherit_defer native

# cSpell:disable
RDEPENDS:${PN} = "dtc-native python3-chardet-native python3-construct-native \
python3-dtschema-wrapper-native python3-packaging-native \
python3-pyyaml-native python3-requests-native"
# cSpell:enable

do_install() {
    install -d ${D}/${libdir}/systemready_scripts
    cp -r ${S}/* ${D}/${libdir}/systemready_scripts
}

do_configure[noexec] = "1"
do_compile[noexec] = "1"
