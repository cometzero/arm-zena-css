#
# SPDX-FileCopyrightText: <text>Copyright 2023-2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

require ts-arm-platforms-extras.inc

EXTRA_OECMAKE:append:fvp-rd-aspen = " \
    -DMM_COMM_BUFFER_ADDRESS=0xffbf0000 \
    -DMM_COMM_BUFFER_SIZE=0x1000 \
"

EXTRA_OECMAKE:append:fvp-rd-aspen = " -D CMAKE_BUILD_TYPE=Release"

SRC_URI:remove:fvp-rd-aspen = " file://0001-Remove-TEE-driver-external-component.patch"
