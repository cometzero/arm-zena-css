#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# cSpell:disable

# t_cose is a new library not handled yet by meta-arm TF-M recipe
LIC_FILES_CHKSUM += "file://../t_cose/LICENSE;md5=b2ebdbfb82602b97aa628f64cf4b65ad"
SRC_URI_TRUSTED_FIRMWARE_M_T_COSE ?= "git://github.com/laurencelundblade/t_cose.git;protocol=https"
# nooelint: oelint.vars.mispell
SRCBRANCH_tcose ?= "dev"
SRC_URI:append = " ${SRC_URI_TRUSTED_FIRMWARE_M_T_COSE};branch=${SRCBRANCH_tcose};name=tcose;destsuffix=git/t_cose"

# v2.0-alpha-2 as T_COSE_VERSION in lib/ext/t_cose/CMakeLists.txt
SRCREV_tcose = "3076010eeb6383f0827bd992c75b68af9311cf1d"

# nooelint: oelint.vars.mispell
PV = "2.2.1+git${SRCPV}"
SRCBRANCH_tfm = "main"
# renovate: name=fvp-rd-aspen/trusted-firmware-m url=https://review.trustedfirmware.org/TF-M/trusted-firmware-m branch=main
SRCREV_tfm = "2d48a7ed057ffe590b3a1acbb4cb48c19a5d4056"

# TFM_EXTRAS_REPO_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_tfm-extras = "main"
SRCREV_tfm-extras = "704cc717adef34135dd925d59d670a092c7eb4af"

# HEAD of tf-m-tests main branch
# nooelint: oelint.vars.mispell
SRCBRANCH_tfm-tests = "main"
SRCREV_tfm-tests = "6db0e83810e14e28db971d5c59e994645ace23c6"

# v6.2.0 as CMSIS_TAG in lib/ext/cmsis/CMakeLists.txt
# nooelint: oelint.vars.mispell
SRCBRANCH_cmsis = "main"
SRCREV_cmsis = "6f0a58d01aa9bd2feba212097f9afe7acd991d52"

# MBEDCRYPTO_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_mbedtls = "mbedtls-3.6"
SRCREV_mbedtls = "c765c831e5c2a0971410692f92f7a81d6ec65ec2"

# MCUBOOT_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_mcuboot = "main"
SRCREV_mcuboot = "2d61c318933819a0f4954fb2a5a957a62c6128ce"

# v1.2 as QCBOR_VERSION in lib/ext/qcbor/CMakeLists.txt
# nooelint: oelint.vars.mispell
SRCBRANCH_qcbor = "master"
SRCREV_qcbor = "92d3f89030baff4af7be8396c563e6c8ef263622"

# PLATFORM_PSA_ADAC_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_tfm-psa-adac = "master"
SRCREV_tfm-psa-adac = "819a254af6fb5eefdcef194ec85d2c7627451351"

FILESEXTRAPATHS:prepend := "${THISDIR}/files/tf-m:"
SRC_URI:append = " \
    file://0001-BL2-Add-function-to-populate-sw-type-field.patch \
    file://0002-rse-css-aspen-Enable-measured-boot-for-TF-M.patch \
    file://0003-rse-css-aspen-Enable-Initial-Attestation-partition.patch \
    file://0004-rse-css-aspen-Increase-buffers-for-EFI-vars.patch \
    file://0005-rse-Route-IC-trigger-to-trigger-output-interface.patch \
    file://0006-rse-css-aspen-Add-support-for-SI-CL0-MHU.patch \
    file://0007-rse-css-aspen-Add-SCMI-driver-to-RSE.patch \
    file://0008-rse-css-aspen-Add-ATU-config-for-SCMI.patch \
    file://0009-rse-css-aspen-SCMI-over-RSE-BL2.patch \
    file://0010-rse-css-aspen-Add-SCMI-Comms-secure-partition.patch \
    file://0011-rse-Remove-the-addition-of-TF-M-SCMI-HAL.patch \
    file://0012-rse-css-aspen-Turn-on-the-SCMI-partition.patch \
    file://0013-rse-css-aspen-Fix-link-time-error-for-TF-M-s-Release.patch \
    file://0014-rse-css-aspen-Align-SCMI-size-with-SCP-Firmware-and-.patch \
    file://0015-rse-css-aspen-Increase-PS-NV-Counter-length.patch \
    file://0016-rse-Return-success-from-tfm_plat_get_boot_seed-and-t.patch \
    file://0017-CC3XX-update-config-to-check-instead-of-assert.patch \
    file://0018-pyproject-Use-older-license-format.patch \
    file://0019-css-aspen-Increase-size-of-AP-region-for-MHU-Pointer.patch \
    file://0020-rse-Change-defaults-to-adapt-platform-to-new-CryptoC.patch \
    file://0021-CC3XX-Enable-CBC_PKCS7_DECRYPT_ARBITRARY-to-fix-psa-.patch \
    file://0022-rse-css-aspen-Add-Safety-Island-Cluster-1-ATU-config.patch \
    file://0023-rse-css-aspen-Add-flash-layout-and-image-ID-for-SI-C.patch \
    file://0024-rse-css-aspen-Add-SI-CL1-pre-and-post-load-hooks.patch \
    file://0025-rse-css-aspen-Skip-loading-CL1-image-if-not-present.patch \
    file://0026-rse-css-aspen-Enable-measured-boot-for-SI-CL1.patch \
    file://0027-css-aspen-Configure-SI-ATU-to-access-AP-NS-SRAM.patch \
    file://0028-rse-DMA-ICS-Fix-OTP-base-address.patch \
    file://0029-rse-DMA-ICS-Fix-integrity-check-value-of-SAM-registe.patch \
    file://0030-rse-css-aspen-Reduce-SCMI-timeout.patch \
    file://0031-rse-css-aspen-Ensure-memory-writes-complete-before-A.patch \
    file://0032-rse-Always-set-MPU-for-ATU-host-access-region.patch \
    file://0033-rse-Disable-AES-tunnelling.patch \
    file://0034-plat-css-aspen-Fix-secondary-BL2-image-slot-offset.patch \
    file://0035-rse-css-aspen-Decrease-allocated-provisioning-bundle.patch \
    file://0036-rse-css-aspen-Reformat-warning-message.patch \
    file://0037-rse-Remove-legacy-message-format-warning-message.patch \
    file://0038-bl1_2-Align-bl1_2-image-selection-function-return-ty.patch \
    file://0039-rse-css-aspen-Define-FWU-specific-flash-offsets-and-.patch \
    file://0040-rse-css-aspen-Implement-FWU-data-types-and-flash-acc.patch \
    file://0041-rse-css-aspen-Adapt-TF-M-bootloaders-to-support-FWU.patch \
    file://0042-rse-css-aspen-Implement-FWU-Shim-Layer.patch \
    file://0043-rse-css-aspen-Enable-firmware-update-partition.patch \
    file://0044-bl2-Add-CMake-option-for-MCUBoot-custom-data-sharing.patch \
    file://0045-rse-css-aspen-Enable-MCUBoot-custom-boot-data-handof.patch \
    file://0046-plat-css-aspen-Enable-ESRT-for-FWU.patch \
    file://0047-rse-css-apen-Add-ATU-window-for-NI710AE-FMU.patch \
    file://0048-plat-css-aspen-Enable-FWU-support-for-SI-CL1.patch \
    file://0049-rse-css-aspen-Add-Safety-Island-ATU-mapping-for-AP-G.patch \
    file://0050-rse-css-aspen-Update-RSE-expansion-interrupt-ID.patch \
    file://0051-test-Generate-test-images-for-FWU-tests.patch \
    file://0052-plat-css-aspen-Workaround-ESRT-construction.patch \
    file://0053-plat-css-aspen-Increase-resource-sizes-for-ACS-tests.patch \
    file://0054-rse-css-aspen-Add-changes-for-runtime-loading-of-AP-.patch \
    file://0055-rse-css-aspen-Add-changes-to-inform-SCP-that-AP-BL2-.patch \
    file://0056-DMA-ICS-Remove-INITSVTOR0-programming-command.patch \
"

# cSpell:enable
