#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require recipes-devtools/fvp/fvp-deliverable.inc

LIC_FILES_CHKSUM = "file://license_terms/license_agreement.html;md5=0b8cc455f25a60a0bd89413c9584a487 \
                    file://license_terms/third_party_licenses/third_party_licenses.txt;md5=54d19c34236f1021eddf6c7e15d92c7f \
                    file://license_terms/third_party_licenses/arm_license_management_utilities/third_party_licenses.txt;md5=4f61d2f0d834d5c29d53d828572fb6fc"

FVP_BUILD_NUMBER ?= "0.0.10181"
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
SRC_URI = "${ARTIFACTORY_URL}/${MODEL_CODE}_${PV_URL}_${FVP_ARCH}.tar.gz;user=${ARTIFACTORY_USER};striplevel=1;pswd=${ARTIFACTORY_KEY};name=${BUILD_ARCH}"
SRC_URI[aarch64.sha256sum] = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg2', \
    '9e9987fc91ebf8ebe5032da28c4fd6fad803d60466876d1ff4c09b781e01564a', \
    '5190adb1d68e47d940967ba0ef3a252747fbc1f99e128eb0d68e901cb251c367', d)}"
SRC_URI[x86_64.sha256sum] = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg2', \
    '7300cc98a8379c896ecb5929427b7d3dbc2983d09f5d21007e57de223bc673fb', \
    'a2fdedbc1309eb2b97f647474b164978e5034b100741abf7c34f9f32e8539786', d)}"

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
