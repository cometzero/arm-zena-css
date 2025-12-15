#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files/${MACHINE}:"

SRC_URI:append = " \
    file://merged_results.json \
    file://waiver.json \
"

# Ensure the EFI System Partition disk image is deployed
do_image_complete[depends] += "efi-system-partition-disk-image-${MACHINE}:do_deploy"

ESP_IMAGE ?= "${DEPLOY_DIR_IMAGE}/efi-system-partition-disk-image-${MACHINE}.img"
FVP_CONFIG[ros.virtio_block1.image_path] = "${ESP_IMAGE}"
