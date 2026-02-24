#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Machine specific configurations

require recipes-bsp/trusted-firmware-m/trusted-firmware-m-2.1.1-src.inc

MACHINE_SRC_REQUIRE ?= ""
MACHINE_SRC_REQUIRE:native-fvp-rd-aspen = "trusted-firmware-m-fvp-rd-aspen-src.inc"
require ${MACHINE_SRC_REQUIRE}

inherit python_setuptools_build_meta
inherit_defer native

RDEPENDS:${PN} = "\
    clang-native \
    python3-cbor2-native \
    python3-click-native \
    python3-cryptography-native \
    python3-imgtool-tfm-native \
    python3-networkx-native \
    python3-pandas-native \
    python3-pkcs11-native \
    python3-pyasn1-native \
    python3-pyelftools-native \
    python3-pyyaml-native \
    python3-rich-native \
"

do_install[postfuncs] += "do_install_image_sign"
do_install_image_sign() {
    # Additionally install default signing certificates
    install -d "${D}/${datadir}/tfm"
    cp -rf "${S}/bl2/ext/mcuboot/"*.pem "${D}/${datadir}/tfm"

    # Make wrapper script accessible from location expected by tfm_sign_images.bbclass
    install -d "${D}${libdir}/tfm-scripts/wrapper"
    ln -sr "${D}${bindir}/mcuboot_imagesign_wrapper" "${D}${libdir}/tfm-scripts/wrapper/wrapper.py"
}
do_install_image_sign[doc] = "Install the default signing assets and helper wrapper for TF-M"
