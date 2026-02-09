#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require recipes-devtools/fvp/fvp-deliverable.inc

LIC_FILES_CHKSUM = "file://license_terms/license_agreement.txt;md5=1a33828e132ba71861c11688dbb0bd16 \
                    file://license_terms/third_party_licenses/third_party_licenses.txt;md5=5e3a194978d88188b5a0eebd263f2ca8 \
                    file://license_terms/third_party_licenses/arm_license_management_utilities/third_party_licenses.txt;md5=4f61d2f0d834d5c29d53d828572fb6fc"

FVP_BUILD_NUMBER ?= "0.0.10205"
PV = "${FVP_BUILD_NUMBER}"

MODEL = "RD-Aspen"
MODEL_CODE:native-cfg1 = "FVP_Zena_CSS_Cfg1"
MODEL_CODE:native-cfg2 = "FVP_Zena_CSS_Cfg2"
# RTL is the same Cfg1 without the Rest-of-System
# Use the Cfg1 FVP as a placeholder
MODEL_CODE:native-rtl = "FVP_Zena_CSS_Cfg1"

ARTIFACTORY_URL ?= "https://developer.arm.com/-/cdn-downloads/permalink/FVPs-Automotive/Arm-Zena-CSS-FVP"
ARTIFACTORY_USER ?= ""
ARTIFACTORY_KEY ?= ""

# Env-provided Aspen fvp path (blank by default)
ASPEN_FVP_PATH ?= ""

# SHA256 checksums for each platform and variant
AARCH64_FVP_CHECKSUM:native-cfg1 = "3815e14d06057f07402c052f8b7f1b143d9db72d56bfd61a73e9fbf641d0635b"
AARCH64_FVP_CHECKSUM:native-cfg2 = "d6a98a01c62ecbc383e23be06c0f1a54037fea1fd602a4e1ca06de2c568dc1a1"
X86_64_FVP_CHECKSUM:native-cfg1 = "64b30ee263c9ae27ec4b145b758c2c7abfbd6ac48de91f947d5bc18cfc736b7d"
X86_64_FVP_CHECKSUM:native-cfg2 = "6095db1a02d25c96e4675e3f274b709029e399e4504eb12e597659fa138e86bf"
# RTL is the same Cfg1 without the Rest-of-System
# Use the Cfg1 FVP as a placeholder
AARCH64_FVP_CHECKSUM:native-rtl = "3815e14d06057f07402c052f8b7f1b143d9db72d56bfd61a73e9fbf641d0635b"
X86_64_FVP_CHECKSUM:native-rtl = "64b30ee263c9ae27ec4b145b758c2c7abfbd6ac48de91f947d5bc18cfc736b7d"

# Download URL contains ${PV_URL}, not ${PV}
# nooelint: oelint.vars.downloadfilename
SRC_URI = "${ARTIFACTORY_URL}/${MODEL_CODE}_${PV_URL}_${FVP_ARCH}.tar.gz;user=${ARTIFACTORY_USER};striplevel=1;pswd=${ARTIFACTORY_KEY};name=${BUILD_ARCH}"
SRC_URI[aarch64.sha256sum] = "${AARCH64_FVP_CHECKSUM}"
SRC_URI[x86_64.sha256sum] = "${X86_64_FVP_CHECKSUM}"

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
