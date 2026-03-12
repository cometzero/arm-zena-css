#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# FVP RD-Aspen specific U-boot support

SRCREV = "87d85139a96a39429120cca838e739408ef971a2"
PV = "2026.01+git${SRCPV}"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
# cSpell:disable
SRC_URI:append:fvp-rd-aspen = " \
        file://0001-arm_ffa-Add-FFA_MEM_SHARE-support.patch \
        file://0002-arm_ffa-Add-FFA_MEM_RECLAIM-support.patch \
        file://0003-fwu_arm_psa-Initialize-the-update-agent.patch \
        file://0004-fwu_arm_psa-Read-the-FWU-directory-through-get_image.patch \
        file://0005-fwu_arm_psa-Add-staging-ABIs.patch \
        file://0006-efi_loader-fwu_arm_psa-Add-set_image-support.patch \
        file://0007-efi_loader-fwu_arm_psa-Allow-keeping-the-FMP-payload.patch \
        file://0008-efi_loader-fwu-fwu_arm_psa-Skip-accepting-the-payloa.patch \
        file://0009-efi_loader-fwu-fwu_arm_psa-Disable-trial-state-handl.patch \
        file://0010-fwu_arm_psa-Add-FWU-acceptance-mechanism.patch \
        file://0011-fwu_arm_psa-Add-ExitBootService-notification-handler.patch \
        file://0012-arm-vexpress64-Enable-RD-Aspen-FWU-support.patch \
        file://0013-fwu_arm_psa-Add-ESRT-support.patch \
        file://0014-arm-virtio_rng-Workaround-extra-random-bytes.patch \
        file://0015-arm-rd-aspen-Enable-Safety-Island-CL1-support-in-FWU.patch \
        file://0016-firmware-psci-Move-RESET2-detection-to-probe.patch \
        file://0017-firmware-psci-Support-EFI-warm-reset.patch \
        file://0018-fwu-Remove-FWU-metadata-from-Arm-PSA-FWU-functions.patch \
        file://boot.cmd \
        file://rd-aspen.cfg \
        file://capsule_dev_priv_key.pem \
        "

# Include different configurations for cfg1/rtl/cfg2
SRC_URI:append:fvp-rd-aspen = " \
    ${@bb.utils.contains('RD_ASPEN_VARIANT', 'cfg1', ' file://rd-aspen-cfg1-extra.cfg', \
    bb.utils.contains('RD_ASPEN_VARIANT', 'rtl',  \
    bb.utils.contains('RD_ASPEN_RTL_VARIANT', 'fpga', ' file://rd-aspen-rtl-fpga-extra.cfg', ' file://rd-aspen-rtl-extra.cfg', d), \
    ' file://rd-aspen-cfg2-extra.cfg', d), d)}"
# cSpell:enable

# cfg1/rtl and cfg2 have different configurations in FWU.
EXTRA_OEMAKE:append = " \
    ${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg1', '', \
    bb.utils.contains('RD_ASPEN_VARIANT', 'rtl',  '',  \
    ' RD_ASPEN_VARIANT=cfg2', d), d)}"

UEFI_SECURE_BOOT ?= "0"

do_configure:prepend() {
    if "${@'true' if oe.types.boolean('${UEFI_SECURE_BOOT}') else 'false'}"; then
        sed -i 's/uefi_sb_auth_vars_name=""/uefi_sb_auth_vars_name="${UEFI_SB_AUTH_VARS_NAME}"/' \
            "${UNPACKDIR}/boot.cmd"
    fi
}

# The generated certificate and user input key file are required to construct
# capsule authentication information. The esl file, generated from the
# certificate, is passed to u-boot which is use to authenticate the capsule.
DEPENDS:append = " openssl-native efitools-native"

# CAPSULE_PRIV_KEY_FILE: By default, this points to a capsule_dev_priv_key.pem
# capsule_dev_priv_key.pem is only used for development and test purposes
# and must not be used in production. Users can set CAPSULE_PRIV_KEY_FILE to
# their own key to replace the capsule_dev_priv_key.pem
CAPSULE_PRIV_KEY_FILE ?= "${WORKDIR}/sources-unpack/capsule_dev_priv_key.pem"

do_compile:prepend() {
    # Use fixed capsule_dev_priv_key.pem key by default, or user-supplied
    # key if assigned
    if [ ! -f "${CAPSULE_PRIV_KEY_FILE}" ]; then
        bbfatal "CAPSULE_PRIV_KEY_FILE '${CAPSULE_PRIV_KEY_FILE}' not found. Please check your key path."
    fi

    bbnote "Using key file: ${CAPSULE_PRIV_KEY_FILE}"
    cp ${CAPSULE_PRIV_KEY_FILE} ${B}/CRT.key

    # Generate self-signed cert from the fixed key
    openssl req -new -x509 -key ${B}/CRT.key -out ${B}/CRT.crt -days 365 -subj "/CN=CRT/"
}

FILES:${PN} += "/capsule_cert_${MACHINE}.*"

do_install:append() {
   install -D -p -m 0444 ${B}/CRT.crt ${D}/capsule_cert_${MACHINE}.crt
   install -D -p -m 0444 ${B}/CRT.key ${D}/capsule_cert_${MACHINE}.key
}

do_deploy:append(){
   cp ${D}/capsule_cert_${MACHINE}.* ${DEPLOYDIR}/
}

addtask deploy after do_install
