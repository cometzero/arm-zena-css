#
# SPDX-FileCopyrightText: <text>Copyright 2025-2026 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

PV_TRACKER_SUBDIR ?= "pv_tracker"

pv_record() {
    install -d "${SYSROOT_DESTDIR}/${PV_TRACKER_SUBDIR}"
    printf '%s\n' "${PV}" > "${SYSROOT_DESTDIR}/${PV_TRACKER_SUBDIR}/${PN}.pv"
}
SYSROOT_PREPROCESS_FUNCS:append = " pv_record"
pv_record[doc] = "Auto-record the caller recipe's PV value"

# pv_read <PN>
# Valid input PV value pattern: major[.minor[.rev]][+git<digits>]
# Return version string major.minor.rev[+build]. If minor or rev field is
# empty in input PV value, set the field to 0 in the return string.
pv_read() {
    pn="$1"

    [ -n "$pn" ] || bbfatal "pv_tracker: missing package name argument"

    local path="${RECIPE_SYSROOT}/${PV_TRACKER_SUBDIR}/${pn}.pv"
    [ -f "$path" ] || bbfatal "pv_tracker: No PV recorded for ${pn} at ${path}"

    # Read first line only
    IFS= read -r line < "$path" || line=""

    # Reject empty line early (gives a clearer error than a regex miss)
    [ -n "$line" ] || bbfatal "pv_tracker: empty PV in ${path}"

    printf '%s' "$line" | grep -Eq '^([0-9]+)(\.([0-9]+)(\.([0-9]+))?)?(\+git[0-9]*)?$' \
        || bbfatal "pv_track: Invalid PV pattern ${line}"

    local base="$line"
    local build=""
    # Split optional +git... part
    case "$line" in
        *+git*) base=${line%%+git*}; build=${line#*+git} ;;
    esac

    # Split base into major, minor and revision parts.
    IFS=. read -r x y z <<EOF
$base
EOF

    # Normalize (strip leading zeros)
    x=$(echo "$x" | sed 's/^0*//')
    y=$(echo "$y" | sed 's/^0*//')
    z=$(echo "$z" | sed 's/^0*//')

    # pad x/y/z with 0 if missing
    x="${x:-0}"
    y="${y:-0}"
    z="${z:-0}"

    # Compose normalized x.y.z
    out="${x}.${y}.${z}"

    # Handle +gitNNN
    if [ -n "$build" ]; then
        out="${out}+${build}"
    fi

    # Output normalized version
    printf '%s' "$out"
}
pv_read[doc] = "Read PV value from PN's file containing its PV value"
