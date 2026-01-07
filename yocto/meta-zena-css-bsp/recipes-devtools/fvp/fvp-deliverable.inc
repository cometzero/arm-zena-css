#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require recipes-devtools/fvp/fvp-common.inc

# The architecture-specific download filename suffix
FVP_ARCH:aarch64 = "Linux_armv8"
FVP_ARCH:x86-64 = "Linux_x86"

# These need to be set
MODEL ?= "unset"
MODEL_CODE ?= "unset"
PV ?= "unset"

S = "${UNPACKDIR}"

# nooelint: oelint.task.nocopy - Recursive copy required to preserve structure
do_install() {
    install -d "${D}${FVPDIR}" "${D}${bindir}"

    cp --archive --no-preserve=ownership "${S}"/* "${D}${FVPDIR}/"

    fvp_link_binaries
}
do_install[doc] = "Installs the FVP binaries and plugins to the target filesystem."

fvp_link_binaries() {
    DIR="${D}${FVPDIR}/bin"

    stat "$DIR"/FVP_* >/dev/null 2>&1 || bbfatal Cannot find FVP binaries in "$DIR"

    for FVP in "$DIR"/FVP_*; do
        ln -rs "$FVP" "${D}${bindir}/$(basename "$FVP")"
    done
    # But not the .so files too
    rm -f "${D}${bindir}"/*.so

    # Symlink all plugins
    for plugin in "${D}${FVPDIR}"/plugins/*.so; do
        ln -rs "$plugin" "${D}${bindir}/$(basename "$plugin")"
    done
}
fvp_link_binaries[doc] = "Creates symlinks to the FVP binaries and plugins in the target's bin directory."
