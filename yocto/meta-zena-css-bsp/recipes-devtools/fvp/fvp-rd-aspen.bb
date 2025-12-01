#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require recipes-devtools/fvp/fvp-ecosystem.inc

LIC_FILES_CHKSUM = "file://license_terms/license_agreement.txt;md5=1a33828e132ba71861c11688dbb0bd16 \
                    file://license_terms/third_party_licenses/third_party_licenses.txt;md5=129c67c486907e7b6b7346c5624c11f8 \
                    file://license_terms/third_party_licenses/arm_license_management_utilities/third_party_licenses.txt;md5=25c38921c5071644ed088288e5bd9b8e"

FVP_BUILD_NUMBER ?= "0.0.10142"
PV = "${FVP_BUILD_NUMBER}"

MODEL = "RD-Aspen"
MODEL_CODE = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg2', \
    'FVP_Zena_CSS_Cfg2', \
    'FVP_Zena_CSS_Cfg1', d)}"

ARTIFACTORY_URL ?= "https://developer.arm.com/-/cdn-downloads/permalink/FVPs-Automotive/Arm-Zena-CSS-FVP"
ARTIFACTORY_USER ?= ""
ARTIFACTORY_KEY ?= ""

# Env-provided Aspen fvp path (blank by default)
ASPEN_FVP_PATH ?= ""

# Download URL contains ${PV_URL}, not ${PV}
# nooelint: oelint.vars.downloadfilename
SRC_URI = "${ARTIFACTORY_URL}/${MODEL_CODE}_${PV_URL}_${FVP_ARCH}.tgz;user=${ARTIFACTORY_USER};pswd=${ARTIFACTORY_KEY};subdir=${BP};name=${BUILD_ARCH}"
SRC_URI[aarch64.sha256sum] = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg2', \
    '9e8883699b3a4a7eadf5cae196ffd5ae420b1d17cf01a866676b6e865f5005d9', \
    '4dc08646a1051d19a1546587375c9188451ed97c0aa2edd3157cbdc01fd76eca', d)}"
SRC_URI[x86_64.sha256sum] = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg2', \
    '31066223a5de4f2f8d983d5d1b5cf4da76fcf353e3167d9f97f6bf7f8282ed11', \
    '23b70c1b935f155b9b9abca75682bb1653da1cbbbc1beb82f3c6b7b2a1c6d610', d)}"

# Mark no COMPATIBLE_HOST for the target, so that FVP related recipes can't be
# run inside the FVP.
COMPATIBLE_HOST = "(aarch64|x86_64).*-linux"
COMPATIBLE_HOST:class-target = "^$"

python() {
    import os
    p = d.getVar('ASPEN_FVP_PATH') or ""
    if  p:
        p = os.path.expanduser(p)
        p = os.path.realpath(p)
        d.setVar('PV', 'local')
        d.setVar('SRC_URI', f"file://{p};subdir=${{BP}}")
        d.setVar('FVP_OVERRIDE', '1')

    if  d.getVar('FVP_OVERRIDE') == '1':
        d.setVarFlag('SRC_URI', 'aarch64.sha256sum', '')
        d.setVarFlag('SRC_URI', 'x86_64.sha256sum', '')
        d.setVar('BB_STRICT_CHECKSUM', 'ignore')
        d.setVar('LICENSE', 'CLOSED')
}
