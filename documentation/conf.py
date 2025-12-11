#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT
import os
import sys
from datetime import datetime

sys.path.insert(0, os.path.abspath(".."))

project = "arm-zena-css"
copyright = f"{datetime.now().year}, Arm Limited (or its affiliates)"
author = 'Arm Ltd.'

# Root document (to be explicit, though Sphinx defaults to "index")
root_doc = "index"

extensions = [
    "sphinx_rtd_theme",
]

templates_path = ["_templates"]
exclude_patterns = ["_build", "Thumbs.db", ".DS_Store"]

html_theme = "sphinx_rtd_theme"
html_static_path = ["_static"]
html_css_files = [
    "css/custom.css",
]