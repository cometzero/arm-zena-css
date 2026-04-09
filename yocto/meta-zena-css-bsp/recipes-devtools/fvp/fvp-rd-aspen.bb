#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require recipes-devtools/fvp/fvp-deliverable.inc

LICENSE_AGREEMENT_MD5 ?= "1a33828e132ba71861c11688dbb0bd16"
THIRD_PARTY_LICENSE_MD5 ?= "5e3a194978d88188b5a0eebd263f2ca8"
ARM_LICENSE_MANAGEMENT_MD5 ?= "4f61d2f0d834d5c29d53d828572fb6fc"

LIC_FILES_CHKSUM = "file://license_terms/license_agreement.txt;md5=${LICENSE_AGREEMENT_MD5} \
                    file://license_terms/third_party_licenses/third_party_licenses.txt;md5=${THIRD_PARTY_LICENSE_MD5} \
                    file://license_terms/third_party_licenses/arm_license_management_utilities/third_party_licenses.txt;md5=${ARM_LICENSE_MANAGEMENT_MD5}"

FVP_BUILD_NUMBER ?= "11.31.25"
PV = "${FVP_BUILD_NUMBER}"

MODEL = "RD-Aspen"
MODEL_CODE:native-cfg1 = "FVP_Zena_CSS_Cfg1"
MODEL_CODE:native-cfg2 = "FVP_Zena_CSS_Cfg2"

ARTIFACTORY_URL ?= "https://developer.arm.com/-/cdn-downloads/permalink/FVPs-Automotive/Arm-Zena-CSS-FVP"
ARTIFACTORY_USER ?= ""
ARTIFACTORY_KEY ?= ""

# Env-provided Aspen fvp path (blank by default)
ASPEN_FVP_PATH ?= ""

# SHA256 checksums for each platform and variant
AARCH64_FVP_CHECKSUM:native-cfg1 = "30f91ddf953b018b780bcd5ff15eef0064d6cada9dea042cb8491f965a180602"
AARCH64_FVP_CHECKSUM:native-cfg2 = "71990f7148152b58f02b80faa133a06abc1911dc7e955c34e031615b412d6432"
X86_64_FVP_CHECKSUM:native-cfg1 = "f178a873c9c1c0e1229d19e06380a6bce1b1f75cf97cc26d8ab4e2f1753877b9"
X86_64_FVP_CHECKSUM:native-cfg2 = "45218539f83f6fb29b7eddd1f22c380419ab949997091c59261427c5a75044b1"

# Download URL contains ${PV_URL}, not ${PV}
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
        d.setVar('SRC_URI', f"file://{p};striplevel=1")
        d.setVar('FVP_OVERRIDE', '1')

    if  d.getVar('FVP_OVERRIDE') == '1':
        d.setVarFlag('SRC_URI', 'aarch64.sha256sum', '')
        d.setVarFlag('SRC_URI', 'x86_64.sha256sum', '')
        d.setVar('BB_STRICT_CHECKSUM', 'ignore')
        d.setVar('LICENSE', 'CLOSED')
}
