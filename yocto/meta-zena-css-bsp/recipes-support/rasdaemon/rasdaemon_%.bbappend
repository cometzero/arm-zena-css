#
# SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

# Machine specific configurations
MACHINE_EXTRAS_RASDAEMON_REQUIRE ?= ""
MACHINE_EXTRAS_RASDAEMON_REQUIRE:fvp-rd-aspen = "rasdaemon-fvp-rd-aspen.inc"

require ${MACHINE_EXTRAS_RASDAEMON_REQUIRE}
