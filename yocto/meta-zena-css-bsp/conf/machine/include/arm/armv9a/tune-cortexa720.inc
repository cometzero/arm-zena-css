#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT
# /* cspell:disable */
#
# Tune Settings for cortex-a720
#
DEFAULTTUNE ?= "cortexa720"

TUNEVALID[cortexa720] = "Enable cortex-a720 specific processor optimizations"
TUNE_CCARGS .= "${@bb.utils.contains('TUNE_FEATURES', 'cortexa720', ' -mcpu=cortex-a720', '', d)}"

require conf/machine/include/arm/arch-armv9-2a.inc

AVAILTUNES                                          += "cortexa720"
ARMPKGARCH:tune-cortexa720                           = "cortexa720"
TUNE_FEATURES:tune-cortexa720                        = "aarch64 crypto cortexa720"
PACKAGE_EXTRA_ARCHS:tune-cortexa720                  = "${PACKAGE_EXTRA_ARCHS:tune-armv9a-crypto} cortexa720"
BASE_LIB:tune-cortexa720                             = "lib64"
# /* cspell:enable */
