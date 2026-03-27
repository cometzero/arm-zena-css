<!--
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT
-->

# Arm® Zena CSS

The Zena CSS is composed of multiple Open Source components which together
demonstrate use cases for the automotive sector, including:

- The [Runtime Security Engine (RSE)][1] running an instance of Trusted
  Firmware-M, which offers boot, cryptography, and secure storage services.

- The Safety Island subsystem, with up to three safety island clusters.

- The firmware for the Primary Compute, using Trusted Firmware-A, U-Boot,
  OP-TEE and Trusted Services. These are configured to be aligned with
  [Arm SystemReady Devicetree][2] (formerly named Arm SystemReady
  IR).

## Arm Zena CSS Documentation

The project's documentation can be browsed at
<https://arm-auto-solutions.docs.arm.com>.

To build a local version of the documentation, you will need [Sphinx][4]
installed in your work environment.

The following commands should be executed on a Linux machine and have been
tested on hosts running Ubuntu 22.04 LTS. These can be used to generate an HTML
version of the documentation under `public/`:

  ```bash
  sudo apt-get install python3-pip
  pip3 install -U -r documentation/requirements.txt
  sphinx-build -b html -a -W documentation public
  ```

To render and explore the documentation, simply open `public/index.html` in a
web browser.

# Disclaimer

Arm is a registered trademark of Arm Limited (or its subsidiaries or affiliates).

[1]: https://trustedfirmware-m.readthedocs.io/en/tf-mv2.1.0/platform/arm/rse/readme.html
[2]: https://www.arm.com/architecture/system-architectures/systemready-compliance-program/systemready-devicetree-band
[3]: https://gitlab.com/soafee/ewaol/meta-ewaol/-/tree/ewaol-2.0.0
[4]: https://www.sphinx-doc.org/

# License
 
This project follows the https://reuse.software/spec-3.3/ for declaring copyright and licensing.
 
The repository contains files under multiple licenses.
 
All license texts and notices are available in the [LICENSES](LICENSES/) directory.
