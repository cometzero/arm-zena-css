#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# fvp-rd-aspen machine specific TFM support

require recipes-bsp/trusted-firmware-m/trusted-firmware-m-fvp-rd-aspen-src.inc

# cSpell:disable

EXTRA_OECMAKE += "-DT_COSE_PATH=${S}/../t_cose"
EXTRA_OECMAKE += "-DTFM_SPM_LOG_LEVEL=LOG_LEVEL_INFO"
EXTRA_OECMAKE += "-DTFM_PARTITION_LOG_LEVEL=LOG_LEVEL_INFO"
# Enable TF-M to generate test images for capsule update
EXTRA_OECMAKE += "${@bb.utils.contains('BUILD_UEFI_CAPSULE', '1', \
                                       '-DCONFIG_TFM_FWU_GEN_TEST_IMAGES=ON', \
                                       '-DCONFIG_TFM_FWU_GEN_TEST_IMAGES=OFF', d)}"

# Enable TF-M TRAM Encryption
EXTRA_OECMAKE += "-DRSE_ENABLE_TRAM:BOOL=ON"

# Set the number of component images in a firmware bank
EXTRA_OECMAKE += "-DNR_OF_IMAGES_IN_FW_BANK=${NR_IMAGES_PER_FWU_BANK}"

# Set the Aspen variant
EXTRA_OECMAKE += " \
    -D TFM_PLATFORM_VARIANT="${@oe.utils.conditional('RD_ASPEN_VARIANT', 'rtl', 'rtl', 'fvp', d)}" \
    -D TFM_RTL_VARIANT="${@oe.utils.conditional('RD_ASPEN_RTL_VARIANT', 'fpga', 'fpga', 'emu', d)}" \
"

# cSpell:enable

COMPATIBLE_MACHINE = "fvp-rd-aspen"
TFM_PLATFORM = "arm/rse/automotive_rd/css-aspen"

TFM_DEBUG = "1"

FILESEXTRAPATHS:prepend := "${THISDIR}/files/tf-m-extras:"

# cSpell:disable
SRC_URI:append = " \
  file://0001-TEMP-SCMI-Comms-Refactor-SCMI-Comms-to-abstract-func.patch;patchdir=${WORKDIR}/git/tfm-extras \
  file://0002-scmi-add-TFM_CRYPTO-dependency-and-increase-stack-fo.patch;patchdir=${WORKDIR}/git/tfm-extras \
"
# cSpell:enable

inherit apply_local_src_patches
LOCAL_SRC_PATCHES_INPUT_DIR = "N/A"

do_apply_local_src_patches() {
    apply_local_src_patches ${S}/lib/ext/qcbor ${WORKDIR}/git/qcbor
    apply_local_src_patches ${S}/lib/ext/mbedcrypto ${WORKDIR}/git/mbedtls
    apply_local_src_patches ${S}/lib/ext/t_cose ${WORKDIR}/git/t_cose
}

do_install() {
  install -D -p -m 0644 ${B}/bin/tfm_s_signed.bin ${D}/firmware/tfm_s_signed.bin
  install -D -p -m 0644 ${B}/bin/bl2_signed.bin ${D}/firmware/bl2_signed.bin
  install -D -p -m 0644 ${B}/bin/bl1_1.bin ${D}/firmware/bl1_1.bin
  install -D -p -m 0644 ${B}/bin/provisioning/combined_provisioning_message.bin \
      ${D}/firmware/combined_provisioning_message.bin
  install -D -p -m 0644 ${B}/bin/rom_dma_ics.bin ${D}/firmware/rom_dma_ics.bin

  install -D -p -m 0644 ${B}/bin/enc_key_s.b64 ${D}/firmware/enc_key_s.b64

  if [ "${BUILD_UEFI_CAPSULE}" = "1" ]; then
    # Install test images for capsule update
    install -D -p -m 0644 ${B}/bin/fwu_test_bl2_signed.bin \
                          ${D}/firmware/fwu_test_bl2_signed.bin
    install -D -p -m 0644 ${B}/bin/fwu_test_tfm_s_signed.bin \
                          ${D}/firmware/fwu_test_tfm_s_signed.bin
  fi

  # Export TF-M interface
  mkdir -p ${D}${includedir}
  cp -r ${B}/api_ns/interface ${D}${includedir}/tfm_interface
}

DEPENDS:remove = "python3-imgtool-native"
DEPENDS += "trusted-firmware-m-scripts-native"
