#!/usr/bin/env python3
"""The forms of the new league and regional cups (0.7.4 slice 26): tools/seasons/new_cup_forms.tsv to
src/recomp_rt/win/season_cup_forms_rows.c. The language of a form: season_cup_forms.h. The columns: file (the cup),
from (the first edition of the form), shift (edition E is in the rules row of season E - shift), form ("-": not
played), sources (the pages read, for a reader; docs/research/2026-12-02-new-cups.md).

    make_new_cup_forms.py          writes the file
    make_new_cup_forms.py --check  fails when the file is not that of the table (ctest season_cup_forms_table)
"""
import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
TABLE = ROOT / "tools/seasons/new_cup_forms.tsv"
OUT = ROOT / "src/recomp_rt/win/season_cup_forms_rows.c"
# The rows of the rules table of each cup: (nation, comp), as new_keys of season_cups_more.c.
KEYS = {
    "new_arg_cup": ("Argentina", "cup"),
    "new_arg_lge_cup": ("Argentina", "league cup"),
    "new_aus_cup": ("Australia", "Australia Cup"),
    "new_bra_nordeste": ("Brazil", "Copa do Nordeste"),
    "new_bra_verde": ("Brazil", "Copa Verde"),
    "new_bra_norte": ("Brazil", "Copa Norte"),
    "new_bra_centro": ("Brazil", "Copa Centro-Oeste"),
    "new_bra_sul": ("Brazil", "Copa Sul-Sudeste"),
    "new_bra_liga": ("Brazil", "Primeira Liga"),
    "new_por_lge_cup": ("Portugal", "Taça da Liga"),
    "new_fin_lge_cup": ("Finland", "Finnish League Cup"),
}
HEAD = """/* Made by tools/seasons/make_new_cup_forms.py from tools/seasons/new_cup_forms.tsv. Do not edit. */
#include "season_cup_forms.h"

const CupFormRow season_cup_form_rows[] = {
"""
TAIL = """};
const int season_cup_form_row_count = (int)(sizeof season_cup_form_rows / sizeof season_cup_form_rows[0]);
"""


def rows():
    out = []
    with open(TABLE, newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE):
            if r["file"] not in KEYS:
                raise SystemExit(f"make_new_cup_forms: unknown file {r['file']}")
            out.append((r["file"], int(r["from"]), int(r["shift"]), None if r["form"] == "-" else r["form"]))
    for a, b in zip(out, out[1:]):
        if a[0] == b[0] and a[1] >= b[1]:
            raise SystemExit(f"make_new_cup_forms: the rows of {a[0]} are not in order")
    return out


def step_key(step):
    """The key of a step, as season_cup_form_step_key."""
    words = step.split()
    first = words[0] + next((w for w in words[1:] if re.match(r"^n\d+$", w)), "")
    if first[0] == "K":
        legs = next(len(w[1:].split(",")) for w in words if w[0] == "@")
        level = next((w for w in words if w in ("P", "E", "A", "AE", "B")), "E")
        pair = next((w[1] for w in words if re.match(r"^p[sdorwqtf]$", w)), "")
        return f"{first}l{legs}{level}{pair}"
    meetings = 2 if "m2" in words else 1
    return f"{first}m{meetings}"


def shapes(forms=None):
    """{(nation, comp): [(edition, shift, "rounds:N cupgroups:G form:...")]} for the format table."""
    out = {}
    for file, first, shift, form in rows() if forms is None else forms:
        text = None
        if form:
            steps = form.split("|")
            ko = sum(s.split()[0][0] == "K" for s in steps)
            groups = sum(int(re.match(r"^[GCZS](\d+)", s.split()[0]).group(1)) for s in steps
                         if s.split()[0][0] != "K")
            text = (f"rounds:{ko}" + (f" cupgroups:{groups}" if groups else "") +
                    " form:" + ",".join(step_key(s) for s in steps))
        out.setdefault(KEYS[file], []).append((first, shift, text))
    return out


def shape_of(nation, comp, season):
    """The pieces of the cup's row of a season, or None."""
    best = None
    for first, shift, text in shapes().get((nation, comp), []):
        if first - shift <= season:
            best = text
    return best


def text():
    lines = []
    for file, first, shift, form in rows():
        if form is None:
            lines.append(f'    {{"{file}", {first}, {shift}, NULL}},')
            continue
        steps = form.split("|")
        lines.append(f'    {{"{file}", {first}, {shift},')
        for i, s in enumerate(steps):
            end = "" if i + 1 < len(steps) else "},"
            part = s + ("|" if i + 1 < len(steps) else "")
            while len(part) > 100:
                cut = part.rfind(",", 0, 100) + 1 or part.rfind(" ", 0, 100) + 1 or 100
                lines.append(f'     "{part[:cut]}"')
                part = part[cut:]
            lines.append(f'     "{part}"{end}')
    return HEAD + "\n".join(lines) + "\n" + TAIL


def main():
    want = text()
    if "--check" in sys.argv[1:]:
        if OUT.read_text(encoding="utf-8") != want:
            print("season_cup_forms_rows.c is not that of new_cup_forms.tsv: run tools/seasons/make_new_cup_forms.py")
            return 1
        print(f"{len(rows())} forms")
        return 0
    OUT.write_text(want, encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
