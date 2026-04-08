#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# cspell:disable-next-line
SRC_URI = "git://github.com/OP-TEE/optee_os.git;branch=master;protocol=https"

# Include the fix of FF-A manifest boot-order handling
SRCREV = "4936f055618d2a6a57ad6be12d557f2fb47a6e88"

FILESEXTRAPATHS:prepend := "${THISDIR}/files/fvp-rd-aspen:"

# cSpell:disable
SRC_URI:append = " \
    file://0001-core-kernel-add-LSP-handling-for-SPs.patch \
    file://0002-core-lsp-add-LSP-for-RAS-error-injection-via-FF-A.patch \
    file://0003-core-arm-add-build-rules-for-LSP-RAS-injection.patch \
    file://0004-plat-automotive_rd-gate-FPGA-UART-settings.patch \
    "
# cSpell:enable

COMPATIBLE_MACHINE      = "fvp-rd-aspen"

#  This Loads RAS Error Injection Logical Secure Partition
RAS_ERROR_INJECTION_LSP                    ?= "1"

EXTRA_OEMAKE += " CFG_CORE_FFA=y \
                  CFG_WITH_SP=y \
                  CFG_DT=y \
                  CFG_TEE_BENCHMARK=n \
                  CFG_TEE_CORE_LOG_LEVEL=3 \
                  CFG_SECURE_PARTITION=y \
                  CFG_MAP_EXT_DT_SECURE=y \
                  ${@'CFG_RAS_LSP_PLAT_RDASPEN=y' if d.getVar('RAS_ERROR_INJECTION_LSP') else ''} \
                  ${@'CFG_RAS_LSP=y' if d.getVar('RAS_ERROR_INJECTION_LSP') else ''} \
                  ${@'CFG_RDASPEN_FPGA=y' if (d.getVar('RD_ASPEN_VARIANT') == 'rtl' and d.getVar('RD_ASPEN_RTL_VARIANT') == 'fpga') else ''} \
                  PLATFORM=${OPTEEMACHINE} \
                  "

TS_INSTALL_PREFIX_PATH = "${RECIPE_SYSROOT}/firmware/sp/opteesp"
