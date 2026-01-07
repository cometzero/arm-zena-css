#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Silence compilation errors from GCC 14.1 due to stricter code validation
CFLAGS:append = " -Wno-int-conversion -Wno-implicit-function-declaration"

COMPATIBLE_MACHINE = "fvp-rd-aspen"

# Trusted Services; v1.2.0
PV = "1.2.0+git${SRCPV}"
SRCREV_trusted-services = "337d474124a20a3d735dd22e5ccb429fb227c0d1"
SRCBRANCH = "integration"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

# cSpell:disable
SRC_URI:append = " \
    file://0001-Initialize-initial-attestation-key-ID.patch \
    file://0002-Fix-unsupported-callbacks-in-SMM-Gateway-SP.patch \
    file://0003-rd-aspen-Increase-shared-memory-and-heap-size.patch \
    file://0004-rd-aspen-Update-Mbed-TLS-to-3.6.4.patch \
    file://0005-Add-RAS-service-and-SP-deployment.patch \
    file://0006-FWU-Enable-Trusted-Services-Proxy-for-Aspen.patch \
    file://0007-rd-aspen-Enable-ESRT-for-FWU.patch \
    file://0008-rd-aspen-Support-Safety-Island-Cluster-1-in-FWU.patch \
    file://0009-FWU-Fix-accepted-field-in-image-directory.patch \
    "
# cSpell:enable

# The following settings are back ported from meta-arm upstream
# to support Trusted Service v1.2.0
# cSpell:disable
# Remove the dependency of newlib
DEPENDS:remove = "ts-newlib"
EXTRA_OECMAKE:remove = "-DNEWLIB_INSTALL_DIR=${STAGING_DIR_HOST}/usr/opteesp/newlib"
# Include libpsats
EXTRA_OECMAKE:append = " -Dlibpsats_ROOT=${STAGING_DIR_HOST}${TS_INSTALL}/lib/cmake/libpsats/"

EXTRA_OECMAKE:append = " -DUEFI_MAX_VARIABLE_SIZE=65536"

# Set BranchProtection to standard
EXTRA_OECMAKE:append = "${@bb.utils.contains('MACHINE_FEATURES', 'arm-branch-protection', ' -DBRANCH_PROTECTION=1', '', d)}"

# Pass value of FWU images to cmake
EXTRA_OECMAKE:append = " -DFWU_IMAGE_COUNT=${NR_IMAGES_PER_FWU_BANK}"
# cfg1 and cfg2 have different configurations of FWU
EXTRA_OECMAKE:append = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg1', '', ' -DRD_ASPEN_VARIANT_CFG2=1', d)}"

UPSTREAM_CHECK_COMMITS = "1"

# Add TF-M dependency for definition of psa_fwu_impl_info_t data structure
DEPENDS += "trusted-firmware-m"
EXTRA_OECMAKE:append = " -DFWU_DEVICE_IMPL_INFO_DEF_FILE:PATH=${RECIPE_SYSROOT}${includedir}/tfm_interface/include/tfm_fwu_impl_info.h"
# Downstream patches cherry picked from meta-arm for Trusted Services v1.2.0
FILESEXTRAPATHS:prepend := "${THISDIR}/files/ts-1.2.0:"
SRC_URI:append = " \
    file://0001-Relax-pyelftools-dependency.patch \
    file://0002-Fix-MbedTLS-3.6-and-GCC-14-compatibility.patch \
    "

# MbedTLS, tag "v3.6.4"
SRC_URI:remove = "git://github.com/ARMmbed/mbedtls.git;name=mbedtls;protocol=https;branch=main;destsuffix=git/mbedtls"
SRC_URI:append = "gitsm://github.com/ARMmbed/mbedtls.git;name=mbedtls;protocol=https;branch=mbedtls-3.6;destsuffix=git/mbedtls"
SRCREV_mbedtls = "c765c831e5c2a0971410692f92f7a81d6ec65ec2"

# Nanopb, tag "nanopb-0.4.8" plus some further fixes
SRCREV_nanopb = "6cfe48d6f1593f8fa5c0f90437f5e6522587745e"
# cSpell:enable
