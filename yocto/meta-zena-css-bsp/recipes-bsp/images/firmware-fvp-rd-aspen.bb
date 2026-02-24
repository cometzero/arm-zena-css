#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

SUMMARY = "The firmware images for fvp-rd-aspen"
DESCRIPTION = "A recipe to generate all the firmware images for fvp-rd-aspen \
using genimage."
LICENSE = "MIT"
# License file is in "layers/poky/meta/files/common-licenses".
# nooelint: oelint.var.licenseremotefile
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
COMPATIBLE_MACHINE = "fvp-rd-aspen"

DEPENDS += "\
    ${SAFETY_ISLAND_CL1_RECIPE} \
    fiptool-native \
    scp-firmware \
    trusted-firmware-a \
    trusted-firmware-m \
"

SRC_URI = "\
    file://${GENIMAGE_CONFIG} \
    file://init_fwu_metadata.py \
"

inherit genimage tfm_sign_image
inherit pv_tracker

# Append image encryption parameters
TFM_IMAGE_SIGN_ARGS += "\
    -L 128  \
    -d "(1,0.0.0+0)" \
    -E"${RECIPE_SYSROOT}/firmware/enc_key_s.b64" \
"

# genimage configuration
GENIMAGE_CONFIG = "firmware.cfg"
GENIMAGE_VARIABLES[RECIPE_SYSROOT] = "${RECIPE_SYSROOT}"
GENIMAGE_VARIABLES[TFM_IMAGE_SIGN_DEPLOY_DIR] = "${TFM_IMAGE_SIGN_DEPLOY_DIR}"
GENIMAGE_VARIABLES[TFM_IMAGE_SIGN_DIR] = "${TFM_IMAGE_SIGN_DIR}"
GENIMAGE_VARIABLES[TFM_BL2_IMAGE_GUID] = "${TFM_BL2_IMAGE_GUID}"
GENIMAGE_VARIABLES[TFM_RUNTIME_IMAGE_GUID] = "${TFM_RUNTIME_IMAGE_GUID}"
GENIMAGE_VARIABLES[SCP_FIRMWARE_IMAGE_GUID] = "${SCP_FIRMWARE_IMAGE_GUID}"
GENIMAGE_VARIABLES[AP_FIP_IMAGE_GUID] = "${AP_FIP_IMAGE_GUID}"
GENIMAGE_VARIABLES[SAFETY_ISLAND_CL1_IMAGE_GUID] = "${SAFETY_ISLAND_CL1_IMAGE_GUID}"

# Image signing configuration
TFA_BL2_BINARY = "bl2.bin"
TFA_BL2_CAPSULE_BINARY = "capsule_bl2.bin"
TFA_BL2_IMAGE_LOAD_ADDRESS = "0x70001c00"
TFA_BL2_SIGN_BIN_SIZE = "0x80000"

TFA_FIP_BINARY = "fip.bin"
TFA_FIP_IMAGE_LOAD_ADDRESS = "0x70090000"
TFA_FIP_SIGN_BIN_SIZE = "0x240000"

SI_CL0_FIRMWARE_BINARY = "si0_ramfw.bin"
SI_CL0_FIRMWARE_CAPSULE_BINARY = "capsule_si0_ramfw.bin"
SI_CL0_FIRMWARE_IMAGE_LOAD_ADDRESS = "0x70083C00"
SI_CL0_FIRMWARE_SIGN_BIN_SIZE = "0x100000"

SI_CL1_FIRMWARE_BINARY = "${SAFETY_ISLAND_CL1_IMAGE}.bin"
SI_CL1_FIRMWARE_IMAGE_LOAD_ADDRESS = "0x70185C00"
SI_CL1_FIRMWARE_SIGN_BIN_SIZE = "0x100000"

# Default security counter
RE_WRAPPER_SECURITY_COUNTER = "1"

get_image_version() {
    RE_LAYOUT_WRAPPER_VERSION="$(pv_read "$1")"
}
get_image_version[doc] = "Override RE_LAYOUT_WRAPPER_VERSION used in image signing"

bump_version() {
    version="$1"

    # Split into parts
    IFS='.' read -r major minor rev_build <<EOF
$version
EOF

    # Increment minor field and print new version
    minor=$(expr "$minor" + 1)
    echo "${major}.${minor}.${rev_build}"
}
bump_version[doc] = "Increase image version value"

do_sign_images() {
    # Sign TF-A BL2
    get_image_version "trusted-firmware-a"
    sign_host_image ${RECIPE_SYSROOT}/firmware/${TFA_BL2_BINARY} \
        ${TFA_BL2_IMAGE_LOAD_ADDRESS} ${TFA_BL2_SIGN_BIN_SIZE}

    # Update BL2 in the FIP image
    cp ${RECIPE_SYSROOT}/firmware/${TFA_FIP_BINARY} \
        ${TFM_IMAGE_SIGN_DEPLOY_DIR}/fip_with_bl2.bin
    fiptool update --tb-fw \
        ${TFM_IMAGE_SIGN_DEPLOY_DIR}/signed_${TFA_BL2_BINARY} \
        ${TFM_IMAGE_SIGN_DEPLOY_DIR}/fip_with_bl2.bin

    # Sign Safety Island CL0 and CL1 image
    get_image_version "scp-firmware"
    sign_host_image ${RECIPE_SYSROOT}/firmware/${SI_CL0_FIRMWARE_BINARY} \
        ${SI_CL0_FIRMWARE_IMAGE_LOAD_ADDRESS} ${SI_CL0_FIRMWARE_SIGN_BIN_SIZE}

    get_image_version "${SAFETY_ISLAND_CL1_RECIPE}"
    cp ${RECIPE_SYSROOT}/firmware/${SI_CL1_FIRMWARE_BINARY} \
       ${B}/safety_island_cl1.bin
    sign_host_image ${B}/safety_island_cl1.bin \
        ${SI_CL1_FIRMWARE_IMAGE_LOAD_ADDRESS} ${SI_CL1_FIRMWARE_SIGN_BIN_SIZE}

    if [ "${BUILD_UEFI_CAPSULE}" != "1" ]; then
        bbnote "Only generate capsule images when capsule generation is enabled"
        return
    fi

    # Sign component binaries with bumped image versions for capsule generation
    # Sign TF-A BL2
    get_image_version "trusted-firmware-a"
    RE_LAYOUT_WRAPPER_VERSION="$(bump_version "${RE_LAYOUT_WRAPPER_VERSION}")"
    cp ${RECIPE_SYSROOT}/firmware/${TFA_BL2_BINARY} \
       ${RECIPE_SYSROOT}/firmware/${TFA_BL2_CAPSULE_BINARY}
    sign_host_image ${RECIPE_SYSROOT}/firmware/${TFA_BL2_CAPSULE_BINARY} \
        ${TFA_BL2_IMAGE_LOAD_ADDRESS} ${TFA_BL2_SIGN_BIN_SIZE}

    # Update BL2 in the FIP image
    cp ${RECIPE_SYSROOT}/firmware/${TFA_FIP_BINARY} \
       ${TFM_IMAGE_SIGN_DEPLOY_DIR}/capsule_fip_with_bl2.bin
    fiptool update --tb-fw \
        ${TFM_IMAGE_SIGN_DEPLOY_DIR}/signed_${TFA_BL2_CAPSULE_BINARY} \
        ${TFM_IMAGE_SIGN_DEPLOY_DIR}/capsule_fip_with_bl2.bin

    # Sign Safety Island CL0 and CL1 images
    get_image_version "scp-firmware"
    RE_LAYOUT_WRAPPER_VERSION="$(bump_version "${RE_LAYOUT_WRAPPER_VERSION}")"
    cp ${RECIPE_SYSROOT}/firmware/${SI_CL0_FIRMWARE_BINARY} \
       ${RECIPE_SYSROOT}/firmware/${SI_CL0_FIRMWARE_CAPSULE_BINARY}
    sign_host_image ${RECIPE_SYSROOT}/firmware/${SI_CL0_FIRMWARE_CAPSULE_BINARY} \
        ${SI_CL0_FIRMWARE_IMAGE_LOAD_ADDRESS} ${SI_CL0_FIRMWARE_SIGN_BIN_SIZE}

    get_image_version "${SAFETY_ISLAND_CL1_RECIPE}"
    RE_LAYOUT_WRAPPER_VERSION="$(bump_version "${RE_LAYOUT_WRAPPER_VERSION}")"
    cp ${RECIPE_SYSROOT}/firmware/${SI_CL1_FIRMWARE_BINARY} \
       ${B}/capsule_safety_island_cl1.bin
    sign_host_image ${B}/capsule_safety_island_cl1.bin \
        ${SI_CL1_FIRMWARE_IMAGE_LOAD_ADDRESS} ${SI_CL1_FIRMWARE_SIGN_BIN_SIZE}
}
do_sign_images[dirs] += "${B}"
do_sign_images[doc] = "Sign flash binaries using imgtool"
# Override task definition to ensure it runs before do_genimage
addtask sign_images after do_prepare_recipe_sysroot before do_genimage

# Generate an initialized PSA Firmware Update (FWU) Metadata binary.
# This binary will be used to populate the Firmware Update Metadata partitions
# in RD-Aspen GPT image layout.
do_init_psa_fwu_metadata() {
    UUID_LIST="${TFM_BL2_IMAGE_GUID} \
               ${TFM_RUNTIME_IMAGE_GUID} \
               ${SCP_FIRMWARE_IMAGE_GUID} \
               ${AP_FIP_IMAGE_GUID}"

    # Extend list for Cfg2
    if [ "${RD_ASPEN_VARIANT}" != "cfg1" ] && [ "${RD_ASPEN_VARIANT}" != "rtl" ]; then
        UUID_LIST="${UUID_LIST} ${SAFETY_ISLAND_CL1_IMAGE_GUID}"
    fi

    # RD-Aspen only supports to update a full firmware bank.
    # Unnecessary to inject image type UUIDs into FWU Metadata.
    python3 ${S}/init_fwu_metadata.py \
                --binary ${RECIPE_SYSROOT}/firmware/init_fwu_metadata.bin \
                --nr_image ${NR_IMAGES_PER_FWU_BANK} \
                --image_type_uuids ${UUID_LIST}
}
do_init_psa_fwu_metadata[doc] = "Initialize PSA Firmware Update Metadata binary"
addtask init_psa_fwu_metadata after do_prepare_recipe_sysroot before do_genimage
