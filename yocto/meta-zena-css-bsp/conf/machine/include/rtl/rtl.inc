#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT
#

IMAGE_FSTYPES += "${INITRAMFS_FSTYPES}"
IMAGE_NAME_SUFFIX = ""
INITRAMFS_IMAGE = "core-image-minimal"
INITRAMFS_IMAGE_BUNDLE = "1"

# Number of images in each bank supported in Firmware Update (FWU).
# All components in FWU process shall share the same value.
# In RTL, 4 component images are supported in FWU:
# RSE BL2, RSE Runtime, SCP-Firmware, AP FIP
NR_IMAGES_PER_FWU_BANK = "4"
