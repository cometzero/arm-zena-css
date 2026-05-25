#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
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
PV = "2.2.2+git${SRCPV}"
SRCBRANCH_tfm = "main"
# renovate: name=fvp-rd-aspen/trusted-firmware-m url=https://review.trustedfirmware.org/TF-M/trusted-firmware-m branch=main
SRCREV_tfm = "48bdbb5415ab9241b3dfcc51280b32cfbf285c1a"

# TFM_EXTRAS_REPO_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_tfm-extras = "main"
SRCREV_tfm-extras = "a90a22b071b3b3ca5fb1312b21a984ad53005d4b"

# HEAD of tf-m-tests main branch
# nooelint: oelint.vars.mispell
SRCBRANCH_tfm-tests = "main"
SRCREV_tfm-tests = "9942938d7f5e69559b83965d82e17e4bbfb871f8"

# v6.2.0 as CMSIS_TAG in lib/ext/cmsis/CMakeLists.txt
# nooelint: oelint.vars.mispell
SRCBRANCH_cmsis = "main"
SRCREV_cmsis = "6f0a58d01aa9bd2feba212097f9afe7acd991d52"

# MBEDCRYPTO_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_mbedtls = "mbedtls-3.6"
SRCREV_mbedtls = "e185d7fd85499c8ce5ca2a54f5cf8fe7dbe3f8df"

# MCUBOOT_VERSION SHA from config/config_base.cmake
# nooelint: oelint.vars.mispell
SRCBRANCH_mcuboot = "tfm"
SRCREV_mcuboot = "dc6c856adddc8a995d144020e3334af7a3c5c72a"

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
    file://0001-rse-css-aspen-Enable-Initial-Attestation-partition.patch \
    file://0002-rse-css-aspen-Increase-buffers-for-EFI-vars.patch \
    file://0003-rse-Route-IC-trigger-to-trigger-output-interface.patch \
    file://0004-rse-css-aspen-Add-support-for-SI-CL0-MHU.patch \
    file://0005-rse-css-aspen-Add-SCMI-driver-to-RSE.patch \
    file://0006-rse-css-aspen-Add-ATU-config-for-SCMI.patch \
    file://0007-rse-css-aspen-SCMI-over-RSE-BL2.patch \
    file://0008-rse-css-aspen-Add-SCMI-Comms-secure-partition.patch \
    file://0009-rse-Remove-the-addition-of-TF-M-SCMI-HAL.patch \
    file://0010-rse-css-aspen-Turn-on-the-SCMI-partition.patch \
    file://0011-rse-css-aspen-Fix-link-time-error-for-TF-M-s-Release.patch \
    file://0012-rse-css-aspen-Align-SCMI-size-with-SCP-Firmware-and-.patch \
    file://0013-rse-css-aspen-Increase-PS-NV-Counter-length.patch \
    file://0014-rse-Return-success-from-tfm_plat_get_boot_seed-and-t.patch \
    file://0015-CC3XX-update-config-to-check-instead-of-assert.patch \
    file://0016-pyproject-Use-older-license-format.patch \
    file://0017-css-aspen-Increase-size-of-AP-region-for-MHU-Pointer.patch \
    file://0018-rse-Change-defaults-to-adapt-platform-to-new-CryptoC.patch \
    file://0019-CC3XX-Enable-CBC_PKCS7_DECRYPT_ARBITRARY-to-fix-psa-.patch \
    file://0020-rse-css-aspen-Add-Safety-Island-Cluster-1-ATU-config.patch \
    file://0021-rse-css-aspen-Add-flash-layout-and-image-ID-for-SI-C.patch \
    file://0022-rse-css-aspen-Add-SI-CL1-pre-and-post-load-hooks.patch \
    file://0023-rse-css-aspen-Skip-loading-CL1-image-if-not-present.patch \
    file://0024-css-aspen-Configure-SI-ATU-to-access-AP-NS-SRAM.patch \
    file://0025-rse-DMA-ICS-Fix-OTP-base-address.patch \
    file://0026-rse-css-aspen-Reduce-SCMI-timeout.patch \
    file://0027-rse-css-aspen-Ensure-memory-writes-complete-before-A.patch \
    file://0028-rse-Always-set-MPU-for-ATU-host-access-region.patch \
    file://0029-rse-Disable-AES-tunnelling.patch \
    file://0030-plat-css-aspen-Fix-secondary-BL2-image-slot-offset.patch \
    file://0031-rse-css-aspen-Reformat-warning-message.patch \
    file://0032-rse-Remove-legacy-message-format-warning-message.patch \
    file://0033-bl1_2-Align-bl1_2-image-selection-function-return-ty.patch \
    file://0034-rse-css-aspen-Define-FWU-specific-flash-offsets-and-.patch \
    file://0035-rse-css-aspen-Implement-FWU-data-types-and-flash-acc.patch \
    file://0036-rse-css-aspen-Adapt-TF-M-bootloaders-to-support-FWU.patch \
    file://0037-rse-css-aspen-Implement-FWU-Shim-Layer.patch \
    file://0038-rse-css-aspen-Enable-firmware-update-partition.patch \
    file://0039-bl2-Add-CMake-option-for-MCUBoot-custom-data-sharing.patch \
    file://0040-rse-css-aspen-Enable-MCUBoot-custom-boot-data-handof.patch \
    file://0041-plat-css-aspen-Enable-ESRT-for-FWU.patch \
    file://0042-rse-css-apen-Add-ATU-window-for-NI710AE-FMU.patch \
    file://0043-plat-css-aspen-Enable-FWU-support-for-SI-CL1.patch \
    file://0044-rse-css-aspen-Add-Safety-Island-ATU-mapping-for-AP-G.patch \
    file://0045-rse-css-aspen-Update-RSE-expansion-interrupt-ID.patch \
    file://0046-test-Generate-test-images-for-FWU-tests.patch \
    file://0047-plat-css-aspen-Workaround-ESRT-construction.patch \
    file://0048-plat-css-aspen-Increase-resource-sizes-for-ACS-tests.patch \
    file://0049-rse-css-aspen-Add-changes-for-runtime-loading-of-AP-.patch \
    file://0050-rse-css-aspen-Add-changes-to-inform-SCP-that-AP-BL2-.patch \
    file://0051-DMA-ICS-Remove-INITSVTOR0-programming-command.patch \
    file://0052-rse-Keep-the-KMU-IAK-seed-slot-unlocked.patch \
    file://0053-rse-css-aspen-Explicitly-set-FWU-state-to-READY-from.patch \
    file://0054-rse-css-aspen-Add-support-for-PPU-FULL_RET-power-mod.patch \
    file://0055-rse-css-aspen-Enable-and-mimic-LBIST-execution-for-S.patch \
    file://0056-rse-css-aspen-Add-CPUHALT-support-for-CL0-and-CL1.patch \
    file://0057-rse-css-aspen-Enable-and-mimic-MBIST-execution-for-S.patch \
    file://0058-bl2-add-crt_memmove-to-BL2-sources-to-fix-linker-err.patch \
    file://0059-rse-css-aspen-Override-platform-specific-AES-KW-key.patch \
    file://0060-rse-css-aspen-Enable-MCUBoot-image-encryption-feature.patch \
    file://0061-rse-css-aspen-Add-terminal-ATU-ID.patch \
    file://0062-rse-css-aspen-Add-ATU-mapping-for-SMCF-support.patch \
    file://0063-rse-DMA-ICS-Write-LCM-seed-registers.patch \
    file://0064-rse-css-aspen-Increase-RSE-clock-frequency-to-align-.patch \
    file://0065-rse-css-aspen-Prevent-SI-RAM-ECC-errors.patch \
    file://0066-rse-css-aspen-Modify-ATU-mapped-peripheral-SRAM-conf.patch \
    file://0067-rse-css-aspen-Support-a-simple-memory-model-instead-.patch \
    file://0068-rse-css-aspen-Stop-SI-clock-gating.patch \
    file://0069-rse-css-aspen-Enable-SI-UART-debug-allowed-bit.patch \
    file://0070-rse-Preserve-provisioning-bundle-during-boot.patch \
    file://0071-rse-skip-SAM-response-configuration-during-secure-pr.patch \
    file://0072-rse-Fix-reset-syndrome-bit-field-handling.patch \
    file://0073-rse-css-aspen-Decrease-number-of-PS-assets-for-RTL.patch \
    file://0074-plat-css-aspen-Increase-resource-size-for-ACS-BBSR-t.patch \
    file://0075-rse-Add-mbedtls-repo-patch-for-psa_unwrap_key.patch \
    file://0076-rse-Add-image-encryption-key-as-built-in-key.patch \
    file://0077-rse-Enable-image-decryption-for-runtime-image-reload.patch \
    file://0078-rse-css-aspen-Erase-flash-before-writes-and-update-n.patch \
    file://0079-rse-Enable-image-validation-after-runtime-image-relo.patch \
    file://0080-rse-css-aspen-Split-AP-ATU-regions-for-MHU-into-S-an.patch \
    file://0081-rse-css-aspen-Load-runtime-KEK-from-KMU-for-builtin-.patch \
    file://0082-rse-automotive_rd-css-aspen-Enable-startup-delay-for.patch \
    file://0083-rse-css-aspen-change-the-peripheral-clock-to-10Mhz.patch \
    file://0084-rse-css-aspen-Avoid-default-peripheral-clock-for-RTL.patch \
    file://0085-rse-css-aspen-add-FPGA-RCC-handshake.patch \
    file://0086-rse-css-aspen-Use-CFI-write-buffer-for-Strata.patch \
"

# cSpell:enable
