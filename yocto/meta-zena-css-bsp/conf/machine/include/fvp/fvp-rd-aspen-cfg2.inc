#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT
#

# Number of images in each bank supported in Firmware Update (FWU).
# All components in FWU process shall share the same value.
# In cfg2, 5 component images are supported in FWU:
# RSE BL2, RSE Runtime, SCP-Firmware, AP FIP, Safety Island Cluster 1.
NR_IMAGES_PER_FWU_BANK = "5"

#FVP executable names for Cfg2
FVP_EXE = "FVP_Zena_CSS_Cfg2"

FVP_TERMINALS[css.smb.si.terminal_uart_si_cluster1] = "SI C1"
FVP_CONSOLES[safety_island_c1] = "terminal_uart_si_cluster1"
FVP_CONFIG[css.smb.si.cluster1_pl011_uart.uart_enable] = "0"
FVP_CONFIG[css.smb.si.CL1_LLRAM_config] = "15"
