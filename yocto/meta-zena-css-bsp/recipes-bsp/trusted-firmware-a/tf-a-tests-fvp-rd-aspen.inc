#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

COMPATIBLE_MACHINE = "(fvp-rd-aspen)"

# TF-A-Tests v2.12
SRCREV= "9d84ad1ceb8256e942213537602c6434577b7bc0"

# cSpell:disable
SRC_URI:append = " \
    file://tests/0001-feat-plat-rdaspen-Introduce-rdaspen-platform-support.patch \
    file://tests/0002-feat-rdaspen-ras-Added-helpers-and-tests-for-cpu-ras.patch \
    file://tests/0003-feat-rdaspen-add-test-for-erxctlr-state.patch  \
    file://tests/0004-feat-rdaspen-add-support-of-AP-GIC-multiview.patch \
"
# cSpell:enable

DEPENDS:remove = "op-tee"

TF_A_TESTS_TYPE ?= "rdaspen"

EXTRA_OEMAKE:append = " \
    ${@'TESTS=${TF_A_TESTS_TYPE}' if d.getVar('TF_A_TESTS_TYPE') else ''} \
    LOG_LEVEL=40 \
"
