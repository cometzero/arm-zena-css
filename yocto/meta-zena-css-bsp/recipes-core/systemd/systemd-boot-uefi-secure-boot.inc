#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

inherit uefi-secure-boot-image-signing

sign_systemd_boot_image() {
    sign_image "${B}/src/boot/systemd-boot${EFI_ARCH}.efi"
}

do_compile[postfuncs] += "sign_systemd_boot_image"
