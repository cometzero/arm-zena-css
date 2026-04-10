..
 # SPDX-FileCopyrightText: <text>Copyright 2026 Arm Limited and/or its
 # affiliates <open-source-office@arm.com></text>
 #
 # SPDX-License-Identifier: MIT

.. _rd-aspen_design_smcf:

==========================================
System Monitoring Control Framework (SMCF)
==========================================

System Monitoring Control Framework overview
============================================

The System Monitoring Control Framework (SMCF) manages on-chip sensors and
monitors. It provides a uniform software interface for controlling different
monitor types and reduces software overhead for sampling and data collection.

SMCF enables coordinated sampling across multiple monitors. Triggers can
originate inside or outside SMCF. The number of supported monitors is
configurable. SMCF also simplifies data collection by combining data from
multiple monitors in a single location or by writing data to a memory-mapped
address that the monitoring agent can access.

SMCF manages sensors, tracks activity counters, and observes system data that
changes over time. It consists of two components: the Monitor Group Interface
(MGI) and the Monitor Local Interface (MLI). Each data source, referred to as a
monitor, connects to an MLI. Monitor data widths range from 1 bit to 64 bits.
Multiple MLIs connect to a single MGI. The MGI exposes the software interface
and applies functions to its group of monitors.

For a complete description of the System Monitoring Control Framework
architecture, programming model, and registers, see the
:link_subs:`smcf-den0108`.

SMCF configuration
==================

Automotive systems integrate multiple on-die monitors to support safety
requirements. Examples include temperature sensors, hot-spot profilers, voltage
monitors, voltage droop detectors, process monitors, delay monitors, and digital
event counters. RD-Aspen FVP demonstrates how SMCF integrates these monitors in
an automotive context.

RD-Aspen FVP implements the following SMCF components:

- One MGI in the SMD Expansion subsystem with one connected MLI
- One MGI per AP cluster in the DSU-120AE, each with one connected MLI

In the current RD-Aspen FVP implementation, all MLIs connect to dummy data
sources. These sources return random values when sampled. All MGIs
support optional periodic sampling and DMA-based delivery of sample data.

The MLI connected to the SMD Expansion MGI models a sensor interface. The MLIs
connected to the MGIs in the AP clusters model Activity Monitoring Unit (AMU)
counter interfaces.

All MGIs route interrupts to SI CL0. These interrupts signal either the
availability of new sample data or an MGI error.

SMCF software flow
==================

SI CL0 manages SMCF and receives measurement data. During startup, SI CL0
firmware configures all MGIs with the same settings:

- Periodic sampling mode with a period of 8,000,000 ``REFCLK`` cycles
- DMA data writes to RAM, with one dedicated memory region per MGI

After configuration, the firmware waits for the PD_SYSTOP power domain to
transition to ON. When this transition occurs, SCP firmware starts sampling on
all MGIs.

When an MGI generates a new sample, it writes the data to RAM using DMA. The MGI
then raises an interrupt. SI CL0 firmware handles the interrupt and logs the
received data samples when logging is enabled.

For information about enabling SMCF data logging, see
:ref:`rd-aspen_design_smcf_validation`.


.. _rd-aspen_design_smcf_validation:

SMCF sample data logging
========================

You can enable or disable SMCF sample data logging to the SI CL0 terminal by
completing the following steps:

- Switch to the tmux pane ``SI CL0 - terminal_uart_si_cluster0``
- Enter ``Ctrl + e`` and press enter
- Enter ``test smcf`` and press enter
- Enter ``Ctrl + d`` and press enter

If the procedure completes successfully, the terminal prints sample data at
regular intervals. The ``PASS``  message indicates that logging is enabled. It
does not validate data correctness. Sample values change each period because the
data is randomly generated.

Example output:

.. code-block:: none

    [CLI_DEBUGGER_MODULE] Entering CLI
    > test smcf
    [CLI_DEBUGGER_MODULE] Exiting CLI
    [    0.823712] [INTEGRATION_TEST] Start: smcf
    [    0.823719] [TEST_SMCF] Set SMCF print to on
    ./module/integration_test/src/mod_integration_test.c:111:test_smcf:PASS

    -----------------------
    1 Tests 0 Failures 0 Ignored
    OK
    [    1.359134] [SMCF_CLIENT] Values for MGI MGI_SMD_SMCF_MGI MLI 0 (Sensor)
    [    1.359145] [SMCF_CLIENT] Value[0] data = 0x6b
    [    1.359153] [SMCF_CLIENT] Value[1] data = 0xdc
    [    1.359161] [SMCF_CLIENT] Value[2] data = 0x1
    [    1.359168] [SMCF_CLIENT] Value[3] data = 0x5a
    [    1.359174] [SMCF_CLIENT] Value[4] data = 0xce
    [    1.359183] [SMCF_CLIENT] Value[5] data = 0x50
    [    1.359190] [SMCF_CLIENT] Value[6] data = 0x3a
    [    1.359198] [SMCF_CLIENT] Value[7] data = 0xcc
    [    1.359205] [SMCF_CLIENT] Value[8] data = 0xde
    [    1.359212] [SMCF_CLIENT] Value[9] data = 0x1
    [    1.359220] [SMCF_CLIENT] Value[10] data = 0xfd
    [    1.359227] [SMCF_CLIENT] Value[11] data = 0x8d
    [    1.359236] [SMCF_CLIENT] Values for MGI MGI_AP_CLUSTER_MGI_0 MLI 0 (AMU)
    [    1.359246] [SMCF_CLIENT] Value[0] data = 0x38
    ...
    [    1.359327] [SMCF_CLIENT] Value[11] data = 0x9e
    [    1.359336] [SMCF_CLIENT] Values for MGI MGI_AP_CLUSTER_MGI_1 MLI 0 (AMU)
    [    1.359346] [SMCF_CLIENT] Value[0] data = 0x29
    ...
    [    1.359428] [SMCF_CLIENT] Value[11] data = 0xa5
    [    1.359437] [SMCF_CLIENT] Values for MGI MGI_AP_CLUSTER_MGI_2 MLI 0 (AMU)
    [    1.359446] [SMCF_CLIENT] Value[0] data = 0xe9
    ...
    [    1.359528] [SMCF_CLIENT] Value[11] data = 0x5f
    [    1.359537] [SMCF_CLIENT] Values for MGI MGI_AP_CLUSTER_MGI_3 MLI 0 (AMU)
    [    1.359547] [SMCF_CLIENT] Value[0] data = 0xc3
    ...
    [    1.359628] [SMCF_CLIENT] Value[11] data = 0xb1
