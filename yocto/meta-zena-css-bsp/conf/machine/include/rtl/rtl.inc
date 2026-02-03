#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT
#

IMAGE_FSTYPES:remove = "wic"
IMAGE_FSTYPES += "${INITRAMFS_FSTYPES}"
INITRAMFS_IMAGE = "core-image-minimal"
INITRAMFS_IMAGE_BUNDLE = "1"
WKS_FILE = ""
EFI_PROVIDER = ""
