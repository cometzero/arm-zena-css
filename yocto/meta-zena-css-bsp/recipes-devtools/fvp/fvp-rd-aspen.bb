#
# SPDX-FileCopyrightText: <text>Copyright 2024-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require recipes-devtools/fvp/fvp-ecosystem.inc

LIC_FILES_CHKSUM = "file://license_terms/license_agreement.txt;md5=1a33828e132ba71861c11688dbb0bd16 \
                    file://license_terms/third_party_licenses/third_party_licenses.txt;md5=54d19c34236f1021eddf6c7e15d92c7f \
                    file://license_terms/third_party_licenses/arm_license_management_utilities/third_party_licenses.txt;md5=25c38921c5071644ed088288e5bd9b8e"

FVP_BUILD_NUMBER ?= "0.0.10158"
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
    'cc1846b944d7891eb52f84b5f4c301770c49a8f37bd8a8294f033b711b4a21f0', \
    'a306815efeb12201567742d35206c663e10c9884aad7931d561c96e5894c620f', d)}"
SRC_URI[x86_64.sha256sum] = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg2', \
    '6babf24d0e90fc9425e4fa756c59ceff60b55e1cc0b9a947b571825888aa4b1e', \
    '389e6822ef8b733e6edb54d599e31f4f855eeb87cab5bc57ea22a21ce3d97449', d)}"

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
