#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

inherit pv_tracker

PV = "2.16.0+git${SRCPV}"
# renovate: name=fvp-rd-aspen/scp-firmware url=https://git.gitlab.arm.com/firmware/SCP-firmware.git branch=main
SRCREV = "07181be79ae968be1479f0c714325ac1a31fe075"

# Patch needs rebasing, but not necessary for now
SRC_URI:remove = "file://0001-OPTEE-Private-Includes.patch"

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
# cSpell:disable
SRC_URI:append = " \
    file://0001-arch-aarch64-Fix-nested-interrupt-issue.patch \
    file://0002-arch-aarch64-Add-utility-function-to-intr-priority.patch \
    file://0003-prod-rdaspen-Introduce-ras-handlers-module-and-FHI-f.patch \
    file://0004-prod-rdaspen-add-SI-side-CPU-RAS-fault-sync-handshak.patch \
    file://0005-test-rdaspen-Add-unit-tests-for-ras-handler-module.patch \
    file://0006-prod-rdaspen-SSU-states-for-RAS-errors.patch \
    file://0007-prod-rdaspen-Refactor-mhu-in-RAS-module.patch \
    file://0008-prod-test_ras-Update-unit-tests-for-MHU-refactor.patch \
    file://0009-prod-rdaspen-Introduce-PFDI-monitor-module.patch \
    file://0010-prod-rdaspen-Introduce-SCMI-PFDI-monitor-module.patch \
    file://0011-prod-rdaspen-Increase-shared-SRAM-size.patch \
    file://0012-prod-rdaspen-Configure-PFDI-monitor-modules.patch \
    file://0013-prod-rdaspen-Add-PFDI-monitor-module-unit-tests.patch \
    file://0014-prod-rdaspen-Add-SCMI-PFDI-monitor-unit-tests.patch \
    file://0015-prod-rdaspen-Update-SCMI-PFDI-monitor-payload-size.patch \
    file://0016-prod-rdaspen-Handle-PD-transitions-in-PFDI-Monitor.patch \
    file://0017-prod-rdaspen-Add-check-debug-print-for-TFP-error.patch \
    file://0018-prod-rdaspen-Add-helper-to-read-SI-SCR-system-config.patch \
    file://0019-product-rdaspen-Update-NI710AE-component-IDs-for-MID.patch \
    file://0020-product-rdaspen-Configure-PPU-for-SI-CL1-and-add-MPU.patch \
    file://0021-product-rdaspen-Add-power-domain-config-for-SI-CL1.patch \
    file://0022-product-automotive-rd-Introduce-gicx00_multiview-mod.patch \
    file://0023-product-rdaspen-Integrate-GIC-multiview.patch \
    file://0024-product-rdaspen-Add-Safety-Island-platform-module.patch \
    file://0025-product-rdaspen-Add-Safety-Island-Cluster-config-for.patch \
    file://0026-product-rdaspen-Update-SMD-part-number.patch \
    file://0027-prod-rdaspen-Enable-DVFS-for-AP-cores.patch \
    file://0028-prod-rdaspen-Rework-FMU-fault-handling.patch \
    file://0029-product-rdaspen-add-ras-intr-to-gic-multiview.patch \
    file://0030-prod-rdaspen-Mark-SI-CL0-shared-RAM-as-non-buffered.patch \
    file://0031-mod-cmn_cyprus-Implement-support-for-more-than-2-sub.patch \
    file://0032-prod-rdaspen-Map-non-hash-DRAM-regions.patch \
    file://0033-mod-cmn_cyprus-Force-non-hash-region-address.patch \
    file://0034-prod-rdaspen-Mark-Cluster-0-shared-RAM-as-non-buffer.patch \
    file://0035-mod-scmi_perf-Stop-SCMI-perf-FCH-events-on-debug-CLI.patch \
    file://0036-prod-rdaspen-Update-configuration-for-SBISTC.patch \
    file://0037-prod-rdaspen-Remove-MHU-sync-design-for-RAS-sync.patch \
    file://0038-prod-rdapsen-Refactor-RAS-module-tests.patch \
    file://0039-prod-rdaspen-Introduce-NI710-AE-FMU-module.patch \
    file://0040-prod-rdaspen-Introduce-NI710-AE-FMU-Test-FMU-module.patch \
    file://0041-prod-fmu-Introduce-NI-710AE-FMU-unit-tests.patch \
    file://0042-prod-rdaspen-Initialize-CMN-before-accessing-periphe.patch \
    file://0043-prod-automoive-rd-GIC-multiview-module-improvements.patch \
    file://0044-prod-rd-aspen-Add-the-AP-GIC-multiview-configuration.patch \
    file://0045-prod-rdaspen-Align-NI-710AE-System-Control-node-inde.patch \
    file://0046-prod-rdaspen-Add-AP-standalone-reset-support.patch \
    file://0047-prod-rdaspen-Add-RSE-SCP-handshake-for-AP-standalone.patch \
    file://0048-prod-rdaspen-Add-unit-tests-for-AP-standalore-reset.patch \
    file://0049-mod-scmi-perf-Limit-fast-channel-process-events-to-a.patch \
    file://0050-mod-scmi_system_power-fix-const-correctness-of-state.patch \
    file://0051-prod-rdaspen-Assign-AP-RAS-FFH-SPI-to-GIC-view-1.patch \
    file://0052-arm-common-Support-CRC-patcher-for-image.patch \
    file://0053-arm-rdaspen-Enable-image-integrity-check-at-boot.patch \
    file://0054-prod-rdaspen-Introduce-sanity-check-for-SCR-configur.patch \
    file://0055-prod-rdaspen-Introduce-sanity-check-for-ATU-configur.patch \
    file://0056-prod-rd-aspen-Add-the-IO-Block-to-the-configurations.patch \
    file://0057-module-smcf-Add-Stop-Sampling-in-smcf-module.patch \
    file://0058-module-amu_smcf_drv-add-support-for-configuring-amu_.patch \
    file://0059-module-amu_smcf_drv-Add-counter_size-parameter.patch \
    file://0060-module-sensor_smcf_drv-Add-support-for-configuring-t.patch \
    file://0061-module-smcf-Add-sampling-period-to-element-configura.patch \
    file://0062-module-smcf-Fix-interrupt-setup-for-module-elements.patch \
    file://0063-module-smcf-Add-MGI-error-handling-ISR.patch \
    file://0064-module-smcf-Change-function-name-according-to-file-w.patch \
    file://0065-module-smcf-Add-regenerated-mock-files.patch \
    file://0066-product-rd-aspen-Enable-SMCF-module.patch \
    file://0067-product-rd-aspen-Enable-AMU-SMCF-Driver-module.patch \
    file://0068-product-rd-aspen-Enable-sensor-and-sensor_smcf_drv-m.patch \
    file://0069-product-rd-aspen-Add-smcf-platform-module.patch \
    file://0070-product-rd-aspen-Add-smcf-client-module.patch \
    file://0071-product-rd-aspen-Add-test-smcf-module.patch \
    file://0072-arch-aarch64-Implement-AArch64-exception-dump.patch \
    file://0073-product-rdaspen-Enable-exception-symtab-and-raise-RA.patch \
    file://0074-module-smcf-Disable-event-queueing.patch \
    file://0075-prod-rdaspen-Fix-CPU-RAS-descriptor.patch \
    file://0076-mod-ni_710ae-Avoid-debug-clock-domain-nodes.patch \
    file://0077-prod-rdaspen-Introduce-clear-memory-module.patch \
    file://0078-prod-rdaspen-Use-a-different-MHUv3-device-for-PFDI-m.patch \
    file://0079-prod-rd-aspen-Bump-up-the-fast-channels-event-interv.patch \
    file://0080-prod-rdaspen-Remove-RoS-programming-for-RTL-variant.patch \
    file://0081-prod-rdaspen-Temporarily-disable-FMU-interrupts-for-.patch \
    file://0082-prod-rdaspen-Configure-peripheral-port-ranges-in-clu.patch \
    file://0083-mod-transport-Add-memory-barriers-around-mailbox-upd.patch \
    file://0084-arch-aarch64-don-t-use-u-suffix-when-passing-immedia.patch \
    file://0085-mod-gtimer-Define-only-one-gtimer-element-fix-access.patch \
    file://0086-prod-rdaspen-Assign-AP-MHUv3-SPI-to-GIC-view-1.patch \
    file://0087-tools-Disable-ArmClang-builds.patch \
    file://0088-mod-cmn_cyprus-Introduce-hash-address-mask-configura.patch \
    file://0089-prod-rdaspen-Use-Arm-RTL-memory-map.patch \
    file://0090-prod-rdaspen-Update-warm-reset-syndrome-on-AP-standa.patch \
    file://0091-prod-rdaspen-Add-PC-SI-CL1-MHUv3-interrupts-to-GIC-m.patch \
    file://0092-prod-rdaspen-Move-SCMI-Non-Secure-memory.patch \
    file://0093-prod-rdaspen-Configure-PFDI-Monitor-for-SICL1.patch \
    file://0094-prod-rdaspen-Add-FPGA-RTL-variant-defines-and-UART-rates.patch \
    file://0095-prod-rdaspen-Set-FPGA-RTL-REFCLK-and-syscnt-increment.patch \
    file://0096-prod-rdaspen-add-fvp-specific-guardrails-for-PFDI.patch \
    file://0097-prod-rdaspen-Rename-NI-710AE-config-names.patch \
    file://0098-prod-rdaspen-Adjust-the-FMU-Error-test-sequence.patch \
    file://0099-prod-rdaspen-Align-SI-ATU-region-verification-table.patch \
    file://0100-prod-rdaspen-Fix-PFDI-monitor-boot-timeout-for-SICL1.patch \
    "
# cSpell:enable

COMPATIBLE_MACHINE = "fvp-rd-aspen"
SCP_PRODUCT_GROUP  = "automotive-rd"
SCP_PLATFORM       = "rdaspen"
FW_TARGETS         = "si0"
FW_INSTALL         = "ramfw"
SCP_LOG_LEVEL      = "INFO"
CMAKE_BUILD_TYPE   = "Debug"

INSANE_SKIP:${PN}-dbg += "buildpaths"

# SI cluster 0 uses the AArch64 architecture
DEPENDS += "gcc-aarch64-none-elf-native"

EXTRA_OECMAKE += " \
    -D SCP_ENABLE_DEBUGGER=1 \
    -D SCP_ENABLE_SCMI_PFDI_MONITOR="${PFDI_MONITOR_SUPPORT}" \
    -D SCP_PC_CONFIGURED_CORES_COUNT=${PC_CPUS_COUNT} \
    -D SCP_PFDI_ONLINE_TIMEOUT_US=100000UL \
    -D SCP_SICL1_PFDI_ONLINE_TIMEOUT_US=60000UL \
    -D SCP_PLATFORM_VARIANT="${@oe.utils.conditional('RD_ASPEN_VARIANT', 'rtl', 'rtl', 'fvp', d)}" \
    -D SCP_RD_ASPEN_VARIANT_CFG1=${@bb.utils.contains('RD_ASPEN_VARIANT', 'cfg1', '1', '0', d)} \
    -D SCP_RTL_VARIANT="${RD_ASPEN_RTL_VARIANT}" \
"
