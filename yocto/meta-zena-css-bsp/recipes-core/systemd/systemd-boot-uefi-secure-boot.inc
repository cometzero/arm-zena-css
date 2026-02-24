#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

inherit uefi_secure_boot_image_signing

sign_systemd_boot_image() {
    sign_image "${B}/src/boot/systemd-boot${EFI_ARCH}.efi"
}
sign_systemd_boot_image[doc] = "Sign the systemd-boot EFI binary with secure boot keys"

do_compile[postfuncs] += "sign_systemd_boot_image"
