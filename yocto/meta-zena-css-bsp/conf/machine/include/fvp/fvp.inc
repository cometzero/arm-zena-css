#
# SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# FVP-only image customization for RD-Aspen

# Number of images in each bank supported in Firmware Update (FWU).
# All components in FWU process shall share the same value.
# In cfg1 4 component images are supported in FWU:
# RSE BL2, RSE Runtime, SCP-Firmware, AP FIP
# Set default value to match cfg1.
NR_IMAGES_PER_FWU_BANK ?= "4"

FVP_PROVIDER ?= "fvp-rd-aspen-native"
# Set default executable name for FVP to match Cfg1
FVP_EXE ?= "FVP_Zena_CSS_Cfg1"

IMAGE_FSTYPES += "wic"
IMAGE_NAME_SUFFIX = ""
WKS_FILE ?= "fvp-rd-aspen-efi-disk.wks.in"
IMAGE_CLASSES += "fvpboot"
EFI_PROVIDER ?= "systemd-boot"

#FVP parameters
FVP_CONSOLES[default] = "terminal_ns_uart0"
FVP_CONSOLES[tf-a] = "terminal_sec_uart"
FVP_CONSOLES[rse] = "terminal_uart"
FVP_CONSOLES[scp] = "terminal_uart_si_cluster0"

FVP_TERMINALS[css.ap_periph.terminal_ns_uart0] = "PC Console"
FVP_TERMINALS[css.ap_periph.terminal_sec_uart] = "PC Secure Console"
FVP_TERMINALS[css.smb.smd.terminal_uart] = "RSE"
FVP_TERMINALS[css.smb.si.terminal_uart_si_cluster0] = "SI C0"

FVP_CONFIG[ros.disable_visualisation] = "1"

FVP_CONFIG[css.smb.rseil.rse.rom.raw_image] = "${DEPLOY_DIR_IMAGE}/rse-rom-image.img"
FVP_CONFIG[css.smb.rseil.rse_flashloader.fname] = "${DEPLOY_DIR_IMAGE}/rse-flash-image.img"
FVP_CONFIG[css.smb.si.ppu.full_ret] = "2"
FVP_CONFIG[ros.flash_loader.fname] = "${DEPLOY_DIR_IMAGE}/ap-flash-image.img"
FVP_CONFIG[ros.virtio_block0.image_path] = "${DEPLOY_DIR_IMAGE}/${IMAGE_LINK_NAME}.wic"
FVP_CONFIG[ros.virtio_net.enabled] ?= "1"
FVP_CONFIG[ros.virtio_net.hostbridge.userNetworking] ?= "1"
FVP_CONFIG[ros.virtio_net.hostbridge.userNetPorts] ?= "2222=22"
FVP_CONFIG[ros.virtio_net.transport] ?= "legacy"
FVP_CONFIG[ros.virtio_rng.enabled] ?= "1"
FVP_CONFIG[ros.dram_size] = "0x100000000"

# Add the image file to Virtio_block1 only when BUILD_UEFI_CAPSULE is enabled.
FVP_CONFIG[ros.virtio_block1.image_path] = "${@bb.utils.contains('BUILD_UEFI_CAPSULE', '1', '${DEPLOY_DIR_IMAGE}/efi-capsule-update-disk-image-fvp-rd-aspen.img', '', d)}"

FVP_CONFIG[css.smb.rseil.DISABLE_GATING] = "1"

# Add PCIe AHCI device for testing gicv4.1 vLPI direct injection
FVP_CONFIG[pcie_group_0.pcie4.hierarchy_file_name]= "<default>"
FVP_CONFIG[pcie_group_0.pcie4.pcie_rc.ahci0.endpoint.ats_supported]= "true"
FVP_CONFIG[pcie_group_0.pcie4.pcie_rc.ahci0.ahci.image_path]= ""

# Enable Flash saving
FVP_CONFIG[css.smb.rseil.rse_flashloader.fnameWrite] = "${DEPLOY_DIR_IMAGE}/rse-flash-image.img"
FVP_CONFIG[ros.flash_loader.fnameWrite] = "${DEPLOY_DIR_IMAGE}/ap-flash-image.img"
FVP_CONFIG[css.smb.rseil.rse_flashloader.write_flash_after_reset] = "true"
FVP_CONFIG[ros.flash_loader.write_flash_after_reset] = "true"

# Enable NV Counters persistence
FVP_CONFIG[css.smb.rseil.rse.lcm_nvm.raw_image] = "${DEPLOY_DIR_IMAGE}/${RSE_NVM_IMAGE}"
FVP_CONFIG[css.smb.rseil.rse.lcm_nvm.read_from_file] = "1"
FVP_CONFIG[css.smb.rseil.rse.lcm_nvm.use_image_file] = "1"

FVP_DATA = "css.smb.rseil.rse.sram1=${DEPLOY_DIR_IMAGE}/combined_provisioning_message.bin@0x20000"

# Add shutdown tag to be able to shutdown the FVP
FVP_CONFIG[css.smb.smd.rse_pl011_uart.shutdown_tag] = "System shutdown complete"

# Set the RSE VM0 and VM1 to 256KB each to align with the specification
FVP_CONFIG[css.smb.rseil.VMADDRWIDTH] = "18"

# The crypto plugin is required for Software Test Library
FVP_EXTRA_ARGS = "--plugin ${COMPONENTS_DIR}/${BUILD_ARCH}/${FVP_PROVIDER}/usr/bin/Crypto.so"

# Set the Reset Syndrome init value to the value expected by TF-M
FVP_CONFIG[css.smb.rseil.RESET_SYNDROME_INIT_VAL] = "0x80000000"

FVP_CONFIG[css.gic_distributor.ITS-count] = "1"

FVP_CONFIG[css.gic_distributor.enable-multiple-views-feature] = "1"

# Enable DMA ICS
FVP_CONFIG[css.smb.hold_rse_cpu_in_reset] = "1"
FVP_CONFIG[css.smb.rseil.rse.sys_ctrl_regs.DMA_BOOT_EN_REG_RESET] = "1"

# Don't auto-open UART windows at FVP boot, so they appear in boot order when opened
FVP_CONFIG[css.smb.smd.rse_pl011_uart.uart_enable] = "0"
FVP_CONFIG[css.smb.si.cluster0_pl011_uart.uart_enable] = "0"
FVP_CONFIG[css.ap_periph.sec_uart.uart_enable] = "0"
FVP_CONFIG[css.ap_periph.ns_uart0.uart_enable] = "0"
