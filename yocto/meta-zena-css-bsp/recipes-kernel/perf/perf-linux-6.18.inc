#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Linux 6.18 requires an additional file to build perf
PERF_SRC:append = " include/uapi/asm-generic/Kbuild"
