#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

inherit pv_tracker

# cSpell:disable-next-line
# renovate: name=fvp-rd-aspen/trusted-firmware-a url=https://review.trustedfirmware.org/TF-A/trusted-firmware-a branch=master
SRCREV_tfa = "bacd68ff6d993d7a65791c8693de2e1e738bc4cf"
PV = "2.14.0+git${SRCPV}"
# cSpell:disable-next-line
SRCBRANCH = "master"

# This also recursively clones TF-A with Submodules1
SRC_GIT_CLONE_OPTS = "gitsm"

LIC_FILES_CHKSUM = "file://docs/license.rst;md5=6ed7bace7b0bc63021c6eba7b524039e"

SRCREV_mbedtls = "e185d7fd85499c8ce5ca2a54f5cf8fe7dbe3f8df"

# cSpell:disable
SRC_URI:remove = " \
    file://0001-fix-zynqmp-handle-secure-SGI-at-EL1-for-OP-TEE.patch \
    file://0001-qemu_measured_boot.c-ignore-TPM-error-and-continue-w.patch \
"
# cSpell:enable

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

# cSpell:disable
SRC_URI:append = " \
    file://0001-feat-pfdi-add-platform-fault-detection-interface-dri.patch \
    file://0002-feat-pfdi-introduce-SMC-service-handlers-for-PFDI.patch \
    file://0003-feat-pfdi-add-default-force-error-handler-and-pfdi-f.patch \
    file://0004-feat-rdaspen-Integrate-Platform-Fault-Detection-Inte.patch \
    file://0005-feat-pfdi-Add-support-to-get-OoR-PFDI-tests-results.patch \
    file://0006-feat-pfdi-Run-OoR-PFDI-tests-on-primary-core.patch \
    file://0007-feat-pfdi-Trigger-secondary-cores-PFDI-tests-from-pr.patch \
    file://0008-feat-aspen-Prevent-secondary-core-boot-if-OoR-PFDI-t.patch \
    file://0009-feat-rdaspen-ras-RAS-intr-handling-for-PC-CPU.patch \
    file://0010-feat-rdaspen-Enable-generic-timer.patch \
    file://0011-feat-rdaspen-Asm-helpers-RAS-CPU.patch \
    file://0012-rdaspen-ras-sync-Add-AP-side-RAS-sync-and-clear.patch \
    file://0013-feat-rdaspen-Add-SBIST-related-Definitions.patch \
    file://0014-feat-rdaspen-Add-SBISTC-handling-for-PFDI-FORCE_ERRO.patch \
    file://0015-feat-pfdi-Add-post_run-hook.patch \
    file://0016-feat-pfdi_monitor-Introduce-SCMI-PFDI-Monitor.patch \
    file://0017-feat-arm-allow-shared-RAM-size-to-be-configured-by-p.patch \
    file://0018-feat-rdaspen-Enable-SCMI-PFDI-Monitor.patch \
    file://0019-feat-rdaspen-Add-implementation-of-Transient-Fault-P.patch \
    file://0020-fix-pfdi-Align-parameter-validation-with-latest-PFDI.patch \
    file://0021-fix-rdaspen-Use-standard-format-for-psci-power-state.patch \
    file://0022-feat-rdaspen-fdts-add-support-for-cpu-idle-states.patch \
    file://0023-feat-pfdi-add-stub-implementation-of-firmware-check.patch \
    file://0024-fix-pfdi-align-with-PFDI-beta-specification.patch \
    file://0025-fdts-rdaspen-enable-DVFS-for-AP-cores.patch \
    file://0026-fix-pfdi-Add-wait-for-secondaries-to-reach-AFF_STATE.patch \
    file://0027-fix-rdaspen-Update-AP-SI-CL0-MHUv3-base-addr-handlin.patch \
    file://0028-fdts-rdaspen-Fix-names-and-properties-for-DVFS-in-de.patch \
    file://0029-fix-rdaspen-Use-the-correct-timer-frame.patch \
    file://0030-fix-pfdi-Align-with-PFDI-beta-specification.patch \
    file://0031-fix-rdaspen-Configure-PFDI-source-to-avoid-patching-.patch \
    file://0032-feat-rdaspen-ras-add-buffer-in-device-tree-and-set-i.patch \
    file://0033-feat-rdaspen-ras-generate-CPER-at-TF-A-EL3.patch \
    file://0034-feat-rdaspen-ras-dump-the-CPER-buffer-contents.patch \
    file://0035-refac-rdaspen-ras-remove-mhu-sync.patch \
    file://0036-feat-rdaspen-add-support-for-AP-GIC-multiview.patch \
    file://0037-feat-rdaspen-Add-AP-standalone-reset-support.patch \
    file://0038-fix-psci-Fix-GIC-bring-up-order-for-graceful-reset.patch \
    file://0039-fix-rdaspen-Initialize-BL31-runtime-console.patch \
    file://0040-feat-rdaspen-add-SMMU-node-to-device-tree.patch \
    file://0041-fix-rdaspen-ras-Mark-CPER-affinity-level-valid.patch \
    file://0042-refac-rdaspen-remove-rse-comms-from-measured-boot.patch \
    file://0043-fix-rdaspen-dts-make-cache-nodes-DT-spec-compliant.patch \
    file://0044-fix-rdaspen-fix-TrustZone-extension-check.patch \
    file://0045-fix-rdaspen-initialize-PFDI-monitoring-for-configure.patch \
    file://0046-fix-rdaspen-use-a-different-MHUv3-device-for-PFDI-mo.patch \
    file://0047-fix-rdaspen-disable-nodes-not-available-on-RTL.patch \
    file://0048-fix-rdaspen-remove-DRAM2-in-case-of-RTL.patch \
    file://0049-fix-rdaspen-disable-access-to-system-counter.patch \
    file://0050-feat-pfdi-Simplify-PFDI-implementation.patch \
    file://0051-feat-rdaspen-hipc-add-device-tree-node-for-rproc-and.patch \
    file://0052-fix-rdaspen-Fix-interrupt-name-of-mbox-in-device-tree.patch \
    file://0053-feat-rdaspen-Extend-DRAM-to-32Gb.patch \
    file://0054-fix-pfdi-force-error-handling-multiple-cpu.patch \
    file://0055-fix-rdaspen-unify-rd-aspen-variant-build-options.patch \
    file://0056-feat-rdaspen-Add-reset-syndrome-value-check-to-bypas.patch \
    file://0057-fix-rdaspen-Clean-up-platform-definitions.patch \
    file://0058-fix-rdaspen-Adjust-logical-addresses-to-reflect-chan.patch \
    file://0059-fix-rdaspen-fix-SI-CL1-RemoteProc-ranges-property.patch \
    file://0060-fix-rdaspen-Increase-the-size-of-HIPC-memory.patch \
    file://0061-style-tfa-checkpatch-cleanup.patch \
    file://0062-feat-rdaspen-split-DT-by-platform-and-gate-RTL-FPGA-UART-config.patch \
    file://0063-fix-rdaspen-remove-guardrail-mapping-DRAM-bank-2.patch \
    file://0064-fix-operand-type-inconsistency.patch \
    file://0065-fix-adding-missing-curly-braces.patch \
    file://0066-fix-psci-system-off-ordering.patch \
    file://0067-feat-rdaspen-use-upstream-dts.patch \
    file://0068-feat-arm-automotive_rd-fix-ARM-CPU-CPER.patch \
"
# cSpell:enable

# TF-A build needs BL32 (OP-TEE) binary as an input parameter. So OP-TEE needs
# to be built first.
DEPENDS += "optee-os"

COMPATIBLE_MACHINE           = "fvp-rd-aspen"
TFA_BUILD_TARGET             = "bl2 fip"
TFA_INSTALL_TARGET           = "bl2 fip"
TFA_DEBUG                    = "1"
TFA_UBOOT                    = "1"
TFA_SPD                      = "spmd"
TFA_SPMD_SPM_AT_SEL2         = "0"
TFA_MBEDTLS                  = "1"
#  This can only be enabled for testing RAS injections.
#  This allows NS to access certain registers which shouldn't be allowed by NS
TFA_EINJ                    ?= "1"
#  Default value is 40 which is INFO level
TFA_LOG_LEVEL               ?= "40"

EXTRA_OEMAKE:append = " \
    PLATFORM_CORE_COUNT=${PC_CPUS_COUNT} \
    LINUX_DTS=${LINUX_DTS} \
    BL32=${RECIPE_SYSROOT}/${nonarch_base_libdir}/firmware/tee-pager_v2.bin \
    MEASURED_BOOT=1 \
    TRUSTED_BOARD_BOOT=1 \
    GENERATE_COT=1 \
    COT=tbbr \
    ${@'FAULT_INJECTION_SUPPORT=${TFA_EINJ}' if d.getVar('TFA_EINJ') else ''} \
    ${@'LOG_LEVEL=${TFA_LOG_LEVEL}' if d.getVar('TFA_LOG_LEVEL') else ''} \
    ARM_ROTPK_LOCATION=devel_rsa \
    ARM_ROTPK_LOCATION_ID=ARM_ROTPK_DEVEL_RSA_ID \
    ROT_KEY=plat/arm/board/common/rotpk/arm_rotprivk_rsa.pem \
    PFDI_SUPPORT="${PFDI_SUPPORT}" \
    SCMI_PFDI_MONITOR="${PFDI_MONITOR_SUPPORT}" \
    ARM_GPT_SUPPORT=1 \
    NR_OF_FW_BANKS=2 \
    NR_OF_IMAGES_IN_FW_BANK=${NR_IMAGES_PER_FWU_BANK} \
    PSA_FWU_SUPPORT=1 \
    RD_ASPEN_VARIANT="${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg1', 'cfg1', \
                                              bb.utils.contains('RD_ASPEN_VARIANT', 'rtl', \
                                              bb.utils.contains('RD_ASPEN_RTL_VARIANT', 'emu', 'emu', 'fpga', d), \
                                              'cfg2', d), d)}" \
"

# If GENERATE_COT is set, then tf-a will try to use local poetry install
# to run the python cot-dt2c command. Disable the local poetry and use
# the provided cot-dt2c.
EXTRA_OEMAKE += "host-poetry="
DEPENDS += "cot-dt2c-native"
