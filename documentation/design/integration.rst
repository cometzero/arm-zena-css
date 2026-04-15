..
 # SPDX-FileCopyrightText: <text>Copyright 2024-2026 Arm Limited and/or its
 # affiliates <open-source-office@arm.com></text>
 #
 # SPDX-License-Identifier: MIT

###########
Integration
###########

The Yocto Project version used by the Reference Software Stack
is |yocto version|; see :link_subs:`common:yocto-prj` for more details.

*****************************
meta-zena-css-bsp Yocto layer
*****************************

The ``meta-zena-css-bsp`` layer primarily depends on the ``meta-arm`` layer
which implements the ``fvp-rd-aspen`` bitbake ``MACHINE`` definition to enable
the Arm Zena CSS to run on the Arm Reference Design RD-Aspen FVP
(FVP_RD_Aspen).

Yocto build configuration
=========================

A set of ``yaml`` configuration files (found at :repo:`yocto/kas`) for
the :link_subs:`kas-build-tool` is provided to support bitbake layer fetching,
project configuration and executing the build and validation.

Yocto layers dependency
=======================

The following diagram illustrates the layers which are integrated as part of
the Reference Software Stack.

|

.. figure:: ../images/yocto_layers_dependency_diagram.*
   :align: center
   :alt: Yocto Layer Dependency

   Yocto Layer Dependency

|

.. note::
  The ``meta-arm-systemready`` layer is only required when building for the
  Arm SystemReady firmware.
