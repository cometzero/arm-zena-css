..
 # SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
 # affiliates <open-source-office@arm.com></text>
 #
 # SPDX-License-Identifier: MIT

#############
Release notes
#############


.. important::

   This page contains release notes for ``arm-zena-css``.
   For common releases and shared content, refer to ``sw-ref-stack/documentation/releasenotes.rst``.

**********
Unreleased
**********

CSS-Aspen
=========

New features
------------

 * Introduced NI-710AE FMU support.
 * Introduced Primary compute standalone reset support.
 * Introduced Cortex-A720AE CPU core RAS FFH support in Linux.
 * Added platform-specific rasdaemon integration for RAS logging on RD-Aspen.
 * Introduced System Monitoring Control Framework.
 * Introduced safety boot support for SI clusters.
 * RSE firmware images Encryption and Decryption.
 * Added support for Linux boot to shell on the Arm Zena CSS Cfg0 RTL.

    * Disabled Fault Management Unit interrupts in the RTL build.
      These interrupts are currently not enabled due to limitations in the RTL implementation.
 * Introduced Secure Firmware Update using capsule-on-disk mechanism.
 * Introduced a Platform Fault Detection Interface for Safety Island Cluster 1.
 * Introduced PFDI monitoring support for Safety Island (SI) cluster 1.
 * SystemReady Devicetree v3.1.1 compliance.
 * Added HIPC support for Baremetal Architecture.

Changed
-------

 * Upgraded openSUSE version to 16.0.
 * Implemented Linux sniff tests for unattended openSUSE installations.
 * Upgraded SystemReady Devicetree ACS version to 3.1.1.
 * Upgraded Trusted Services version to 1.3.0.
 * Upgraded U-Boot version to 2026.01.
 * Replaced Fedora Server with Rocky Linux 10.1.
 * SystemReady builds use upstream Linux device tree (zena-css-fvp.dts)

 .. _RD-Aspen_limitations:

Limitations
-----------

 * OP-TEE v4.7.0 doesn't support FF-A Notification pending interrupt and
   Schedule Receiver interrupt.

   When Linux FF-A driver discovers that those 2 FF-A features are not
   supported, it outputs the following error message in Application Processor
   (AP) Non-secure world terminal and terminates notification feature setup.
   FF-A notification feature is not mandatory and FF-A communication in AP is
   not affected.

   .. cspell:disable

   .. code-block:: console

     ARM FF-A: Notification setup failed -95, not enabled

   .. cspell:enable

 * Trusted Services (TS) Logging Service is not enabled in CSS-Aspen.

   TS System Management Mode Gateway (SMM Gateway) secure partition outputs the
   following error messages in AP Secure world terminal, when it attempts to
   discover Logging Service during its initialization.
   SMM Gateway functionalities are not changed or affected when Logging Service
   is not enabled in TS v1.3.0.

   .. cspell:disable

   .. code-block:: console

     E/SMMGW: open_session:90 sp_msg_send_direct_req(): error -4
     E/SMMGW: find_and_open_session:168 no SP found supporting protocol version 1 and the requested service
     E/SMMGW: close_session:442 session is already closed
     E/SMMGW: ts_rpc_caller_sp_deinit:524 failed to close session
     E/SMMGW: sp_init:162 Logging service discovery failed, falling back to console log

   .. cspell:enable

 * In the HIPC, the ``iperf`` parameter ``-l/–length`` should be less than 1473
   (IP and UDP overhead) in the case of Zephyr running as a UDP server since it
   does not support IP fragmentation.

 * FMU software module uses only aggregated outputs from the
   Fault Management Unit (FMU). The system connects this fault signal to the
   interrupt controller. When the interrupt controller receives the signal, the
   FMU software parses the FMU tree. It then locates the corresponding error
   record. The parsing logic assumes that each leaf FMU provides one critical
   signal and one non-critical signal. This assumption does not hold for the
   NI-710AE FMU. This FMU can generate two non-critical faults: corrected errors
   (CE) and uncorrected errors (UE). The parsing tree supports only one
   non-critical signal. The system discards the second fault. As a result, the
   driver cannot identify the fault source or access the error record for the
   second non-critical fault.

Known issues
------------

 * When CSS-Aspen starts for the first time, TS SE-Proxy secure partition
   outputs the following error messages in AP Secure world terminal.

   .. cspell:disable

   .. code-block:: console

     E/SEPROXY: secure_storage_ipc_remove:115 ipc_remove: failed to psa_call: -140
     E/SEPROXY: secure_storage_ipc_remove:115 ipc_remove: failed to psa_call: -140

   .. cspell:enable

   This is normal and expected behavior. When SMM Gateway stores new variables,
   it calls SE-Proxy to remove 2 SMM variable indexes from RSE Protected Storage
   (PS) flash and store new ones.
   On the first boot, the default PS implementation erases PS flash to create an
   empty flash layout. Those 2 SMM variable indexes don't exist in PS flash when
   SMM Gateway attempts to remove them for the first time. As a result, PS
   returns the error code ``PSA_ERROR_DOES_NOT_EXIST`` (``-140``) to SE-Proxy.

   SMM Gateway will create SMM variable indexes in PS flash if they don't exist.
   On subsequent boots, those SMM variable indexes are preserved in PS flash and
   therefore SE-Proxy does not report this error.

 * After a successful Secure Firmware Update (Secure FWU), any subsequent update
   attempt will fail. The following message is observed in the AP non-secure
   world terminal:

   .. cspell:disable

   .. code-block:: console

     Firmware update failed: <NULL>
     Applying capsule fw.cap failed.

   .. cspell:enable

   Secure FWU is unable to write images to the ``FIP_B`` firmware image bank in
   AP Flash. This is due to a conflict in the ATU mappings. Specifically, the
   mapping for the AP Flash region corresponding to ``FIP_B`` overlaps with
   another existing ATU mapping.
