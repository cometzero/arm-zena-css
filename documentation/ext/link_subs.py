# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

from docutils import nodes

"""
Expected format for `link_subs` in conf.py:

link_subs = {
    'common': {
        'linux': ('Linux Platform', 'https://example.com/linux'),
        'windows': ('Windows Platform', 'https://example.com/windows')
    },
    'arm': {
        'arm_specific': ('Arm Docs', 'https://example.com/arm-docs')
    }
}

Expected usage in the .rst documents:
:link_subs:`<first level key>:<second level key>`, when <first level key> is
not specified, it will point to 'common'.

:link_subs:`arm:arm_specific` will point to 'arm', 'arm_specific'.
"""


def link_subs(name, rawtxt, text, lineno, inliner, options=None, content=None):
    parts = text.split(":")

    if len(parts) == 1:
        platform, key = "common", text
    elif len(parts) == 2:
        platform, key = tuple(parts)
    else:
        msg = inliner.reporter.error(
            f"Can't extract link key from {text}. "
            "Format shall be '<key>' or '<platform>:<key>'.",
            line=lineno
        )
        return [inliner.problematic(rawtxt, rawtxt)], [msg]

    try:
        subs = link_subs.subs_dict[platform][key]
    except KeyError:
        msg = inliner.reporter.error(
            f"Key '[{platform}][{key}]' not found in link_subs!",
            line=lineno
        )
        return [inliner.problematic(rawtxt, rawtxt)], [msg]

    node = nodes.reference(text, subs[0], refuri=subs[1])

    return [node], []


def get_dict(app):
    config = app.config.link_subs
    if not isinstance(config, dict) or any(not isinstance(v, dict)
       for v in config.values()):
        raise ValueError(
            "The 'link_subs' config must be a dictionary of dictionaries."
            )
    if any(not isinstance(v, tuple) or len(v) != 2
           for platform in config.values() for v in platform.values()):
        raise ValueError(
            "Entry values shall be tuple ('User text', 'Link')"
            )

    if "common" not in config:
        config["common"] = {}
    link_subs.subs_dict = config


def setup(app):
    app.add_config_value('link_subs', {'common': {}}, True)
    app.add_role('link_subs', link_subs)
    app.connect("builder-inited", get_dict)

    return {
        'version': '0.1',
        'parallel_read_safe': True,
        'parallel_write_safe': True,
    }
