#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

SUMMARY = "The UEFI capsule generation for fvp-rd-aspen"
DESCRIPTION = "A recipe to generate fvp-rd-aspen UEFI capsule."
LICENSE = "MIT"
# License file is in "layers/poky/meta/files/common-licenses".
# nooelint: oelint.var.licenseremotefile
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
COMPATIBLE_MACHINE = "fvp-rd-aspen"

DEPENDS := ""

inherit uefi_capsule
inherit image

IMAGE_FSTYPES += "uefi_capsule"

# We don't need a rootfs but the uefi_capsule class can only be
# used with the image class so inherit it and disable most of the features.
IMAGE_FEATURES = ""
IMAGE_FEATURES:remove = "cloud-service"
EXTRA_IMAGE_FEATURES = ""

INHIBIT_DEFAULT_DEPS = "1"
RDEPENDS_${PN} = ""
RRECOMMENDS_${PN} = ""

deltask do_prepare_recipe_sysroot
deltask do_flush_pseudodb
deltask do_image_qa
do_rootfs[depends] = ""
do_rootfs[noexec] = "1"
do_image[noexec] = "1"
do_image_complete[noexec] = "1"
do_testimage[noexec] = "1"
do_build[depends] = ""

IMAGE_CLASSES:remove = "create-spdx-image-3.0"

# Create an empty dummy payload file required for capsule generation
create_dummy_image() {
    # Output the dummy image payload to ${DEPLOY_DIR_IMAGE} for the
    # SystemReady ACS recipe to use.
    # Otherwise, SystemReady ACS test recipe might not be able to reuse it
    # to generate test capsule files.
    dd if=/dev/zero of=${DEPLOY_DIR_IMAGE}/capsule_dummy_payload.bin bs=1 count=16
}
create_dummy_image[doc] = "This creates an empty dummy payload file"
create_dummy_image[dirs] = "${DEPLOY_DIR_IMAGE}"
do_image_uefi_capsule[prefuncs] += "create_dummy_image"

do_image_uefi_capsule[cleandirs] += "${IMGMANIFESTDIR}"

# UEFI capsule configuration
CAPSULE_IMGTYPE = ""
IMGDEPLOYDIR = "${DEPLOY_DIR_IMAGE}"
CAPSULE_VERSION ?= "1"
CAPSULE_LOWEST_SUPPORTED_VERSION ?= "1"
UEFI_FIRMWARE_BINARY = "efi-capsule-update-image.img"
CAPSULE_MONOTONIC_COUNT = "0"
CAPSULE_EXTRA_ARGS ?= "--capflag PersistAcrossReset"

# Payloads settings
PAYLOAD_CERTIFICATE_PATH = "${DEPLOY_DIR_IMAGE}/capsule_cert_${MACHINE}.crt"
PAYLOAD_HARDWARE_INSTANCE = "1"
PAYLOAD_MONOTONIC_COUNT = "1"
PAYLOAD_PRIVATE_KEY_PATH = "${DEPLOY_DIR_IMAGE}/capsule_cert_${MACHINE}.key"
CAPSULE_SELECTED_COMPONENTS = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg1', \
                                                        'BL2 TFM_S SCP-FW FIP DUMMY_START DUMMY_END', \
                                                        'BL2 TFM_S SCP-FW FIP SI-CL1 DUMMY_START DUMMY_END', d)}"

# All capsule fields are reset and initialized with DUMMY_START since it is the first payload
# DUMMY_START
CAPSULE_ALL_COMPONENTS = "DUMMY_START"
CAPSULE_CERTIFICATE_PATHS = "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS = "6f784cbf-7938-5c23-8d6e-24d2f1410fa9"
CAPSULE_INDEXES = "${@int(d.getVar('NR_IMAGES_PER_FWU_BANK')) + 1}"
CAPSULE_HARDWARE_INSTANCES = "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS = "${PAYLOAD_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS = "${PAYLOAD_PRIVATE_KEY_PATH}"
# All the payloads are located from ${DEPLOY_DIR_IMAGE}.
# This location will be reused by SystemReady ACS test recipe in its test
# capsule generation json file.
UEFI_FIRMWARE_BINARIES = "${DEPLOY_DIR_IMAGE}/capsule_dummy_payload.bin"
CAPSULE_FW_VERSIONS = "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS = "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

# TF-M BL2
CAPSULE_ALL_COMPONENTS += "BL2"
CAPSULE_CERTIFICATE_PATHS += "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS += "${TFM_BL2_IMAGE_GUID}"
CAPSULE_INDEXES += "1"
CAPSULE_HARDWARE_INSTANCES += "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS += "${CAPSULE_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS += "${PAYLOAD_PRIVATE_KEY_PATH}"
UEFI_FIRMWARE_BINARIES += "${DEPLOY_DIR_IMAGE}/fwu_test_bl2_signed.bin"
CAPSULE_FW_VERSIONS += "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS += "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

# TF-M Secure runtime
CAPSULE_ALL_COMPONENTS += "TFM_S"
CAPSULE_CERTIFICATE_PATHS += "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS += "${TFM_RUNTIME_IMAGE_GUID}"
CAPSULE_INDEXES += "2"
CAPSULE_HARDWARE_INSTANCES += "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS += "${CAPSULE_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS += "${PAYLOAD_PRIVATE_KEY_PATH}"
UEFI_FIRMWARE_BINARIES += "${DEPLOY_DIR_IMAGE}/fwu_test_tfm_s_signed.bin"
CAPSULE_FW_VERSIONS += "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS += "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

# SCP-Firmware
CAPSULE_ALL_COMPONENTS += "SCP-FW"
CAPSULE_CERTIFICATE_PATHS += "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS += "${SCP_FIRMWARE_IMAGE_GUID}"
CAPSULE_INDEXES += "3"
CAPSULE_HARDWARE_INSTANCES += "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS += "${CAPSULE_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS += "${PAYLOAD_PRIVATE_KEY_PATH}"
UEFI_FIRMWARE_BINARIES += "${DEPLOY_DIR_IMAGE}/signed_capsule_si0_ramfw.bin"
CAPSULE_FW_VERSIONS += "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS += "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

# TF-A FIP
CAPSULE_ALL_COMPONENTS += "FIP"
CAPSULE_CERTIFICATE_PATHS += "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS += "${AP_FIP_IMAGE_GUID}"
CAPSULE_INDEXES += "4"
CAPSULE_HARDWARE_INSTANCES += "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS += "${CAPSULE_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS += "${PAYLOAD_PRIVATE_KEY_PATH}"
UEFI_FIRMWARE_BINARIES += "${DEPLOY_DIR_IMAGE}/capsule_fip_with_bl2.bin"
CAPSULE_FW_VERSIONS += "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS += "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

# SI-CL1
CAPSULE_ALL_COMPONENTS += "SI-CL1"
CAPSULE_CERTIFICATE_PATHS += "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS += "${SAFETY_ISLAND_CL1_IMAGE_GUID}"
CAPSULE_INDEXES += "5"
CAPSULE_HARDWARE_INSTANCES += "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS += "${CAPSULE_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS += "${PAYLOAD_PRIVATE_KEY_PATH}"
UEFI_FIRMWARE_BINARIES += "${DEPLOY_DIR_IMAGE}/signed_capsule_safety_island_cl1.bin"
CAPSULE_FW_VERSIONS += "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS += "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

# DUMMY_END
CAPSULE_ALL_COMPONENTS += "DUMMY_END"
CAPSULE_CERTIFICATE_PATHS += "${PAYLOAD_CERTIFICATE_PATH}"
CAPSULE_GUIDS += "b57e432b-a250-5c73-93e3-90205e64baba"
CAPSULE_INDEXES += "${@int(d.getVar('NR_IMAGES_PER_FWU_BANK')) + 2}"
CAPSULE_HARDWARE_INSTANCES += "${PAYLOAD_HARDWARE_INSTANCE}"
CAPSULE_MONOTONIC_COUNTS += "${CAPSULE_MONOTONIC_COUNT}"
CAPSULE_PRIVATE_KEY_PATHS += "${PAYLOAD_PRIVATE_KEY_PATH}"
UEFI_FIRMWARE_BINARIES += "${DEPLOY_DIR_IMAGE}/capsule_dummy_payload.bin"
CAPSULE_FW_VERSIONS += "${CAPSULE_VERSION}"
CAPSULE_LOWEST_SUPPORTED_VERSIONS += "${CAPSULE_LOWEST_SUPPORTED_VERSION}"

do_image_uefi_capsule[depends] += "firmware-${MACHINE}:do_sign_images"
do_image_uefi_capsule[depends] += "u-boot:do_deploy"
