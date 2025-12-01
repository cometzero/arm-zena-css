#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files/${MACHINE}:"

SRC_URI:append = " \
    file://bbsr_fwts.json \
    file://bbsr_sct.json \
    file://bsa.json \
    file://capsule_update.json \
    file://dt_kselftest.json \
    file://dt_validate.json \
    file://edk2_test_parser.json \
    file://ethtool_test.json \
    file://fwts.json \
    file://post_script.json \
    file://psci.json \
    file://read_write_check_blk_devices.json \
    file://sct.json \
    file://ethtool_test_linux-debian-13.0.0.json \
    file://pfdi.json \
    file://waiver.json \
"

# Ensure the EFI System Partition disk image is deployed
do_image_complete[depends] += "efi-system-partition-disk-image-${MACHINE}:do_deploy"

ESP_IMAGE ?= "${DEPLOY_DIR_IMAGE}/efi-system-partition-disk-image-${MACHINE}.img"
FVP_CONFIG[ros.virtio_block1.image_path] = "${ESP_IMAGE}"
