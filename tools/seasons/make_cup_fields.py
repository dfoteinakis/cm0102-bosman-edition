#!/usr/bin/env python3
"""The real fields of the engine's cups (0.7.4, L33): src/recomp_rt/win/season_cup_fields_table.c from three tables.

    make_cup_fields.py          writes the file
    make_cup_fields.py --check  fails when the file is not that of the tables (ctest season_cup_fields_table)

cup_fields.tsv       file, season (the first one), full (the divisions whose clubs all enter, the strongest first, by their
                     names in the data of the original, ";" between them, "/"
                     between divisions of one level), near (the divisions that fill the missing
                     places first, or "-": the other clubs by strength), source
cup_field_clubs.tsv  a number, the nation and the long name of a club in a database
cup_field_names.tsv  file, season, the real clubs that a season page names and a database holds, the pages. A club is its
                     number, with "/" the numbers of its other names (one of them enters)
"""
import csv
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
HERE = ROOT / "tools/seasons"
OUT = ROOT / "src/recomp_rt/win/season_cup_fields_table.c"
NATIONS = {"bel": "Belgium", "den": "Denmark", "gre": "Greece", "hol": "Holland", "jap": "Japan", "rus": "Russia",
           "tur": "Turkey"}


def rows(name):
    with open(HERE / name, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE))


def fail(text):
    raise SystemExit("make_cup_fields.py: " + text)


def literal(text):
    out = ""
    for b in text.encode("cp1252"):
        out += "\\%03o" % b if b < 32 or b > 126 or chr(b) in '"\\' else chr(b)
    return '"' + out + '"'


def text():
    clubs = rows("cup_field_clubs.tsv")
    for c in clubs:
        c["name"] = c["name"].replace("\\t", "\t")          # some records hold a tab before the name
    nation = [c["nation"] for c in clubs]
    for i, c in enumerate(clubs):
        if int(c["club"]) != i or not c["name"] or len(c["name"].encode("cp1252")) > 51:
            fail(f"cup_field_clubs.tsv: bad club {c['club']}")
        if i and (nation[i - 1], clubs[i - 1]["name"].encode("cp1252")) >= (nation[i], c["name"].encode("cp1252")):
            fail(f"cup_field_clubs.tsv: club {i} is not after club {i - 1} (nation, name)")
    out = ["/* Made by tools/seasons/make_cup_fields.py from tools/seasons/cup_fields.tsv, cup_field_clubs.tsv and",
           " * cup_field_names.tsv. Do not edit. */", '#include "season_cup_fields.h"', "",
           "const SeasonCupFieldClub season_cup_field_clubs[] = {"]
    short = {v: k for k, v in NATIONS.items()}
    if any(n not in short for n in nation):
        fail("cup_field_clubs.tsv: unknown nation")
    out += ["    {%s, %s}," % (literal(short[c["nation"]]), literal(c["name"])) for c in clubs]
    out += ["};", "const int season_cup_field_club_count = (int)(sizeof season_cup_field_clubs / sizeof "
            "season_cup_field_clubs[0]);", ""]
    seen, lists, table = None, [], []
    for k, r in enumerate(rows("cup_field_names.tsv")):
        real = [[int(x) for x in w.split("/")] for w in r["clubs"].split()]
        pairs = sorted((x, t) for t, w in enumerate(real) for x in w)
        ids, key = [x for x, _ in pairs], (r["file"], int(r["season"]))
        want = NATIONS[r["file"].split("_")[0]]
        if ids != sorted(set(ids)) or not ids or any(not 0 <= i < len(clubs) or nation[i] != want for i in ids):
            fail(f"cup_field_names.tsv: bad clubs of {key}")
        if not r["pages"].startswith("https://") or (seen and key <= seen):
            fail(f"cup_field_names.tsv: {key} has no page or is out of order")
        seen = key
        lists.append("static const SeasonCupFieldReal n%d[] = {" % k)
        for i in range(0, len(pairs), 10):
            lists.append("    " + " ".join("{%d, %d}," % x for x in pairs[i:i + 10]))
        lists.append("};")
        table.append('    {"%s", %d, %d, n%d},' % (key[0], key[1], len(ids), k))
    out += lists + ["", "const SeasonCupFieldNames season_cup_field_names[] = {"] + table
    out += ["};", "const int season_cup_field_names_count = (int)(sizeof season_cup_field_names / sizeof "
            "season_cup_field_names[0]);", "", "const SeasonCupField season_cup_fields[] = {"]
    seen = None
    for r in rows("cup_fields.tsv"):
        key = (r["file"], int(r["season"]))
        if seen and key <= seen or not r["full"] or not r["source"] or r["file"].split("_")[0] not in NATIONS:
            fail(f"cup_fields.tsv: bad row {key}")
        seen = key
        near = "NULL" if r["near"] == "-" else literal(r["near"])
        out.append('    {"%s", %d, %s, %s},' % (key[0], key[1], literal(r["full"]), near))
    out += ["};", "const int season_cup_field_count = (int)(sizeof season_cup_fields / sizeof season_cup_fields[0]);", ""]
    return "\n".join(out)


def main():
    made = text()
    if "--check" in sys.argv[1:]:
        if not OUT.exists() or OUT.read_text(encoding="ascii") != made:
            fail(f"{OUT.name} is not the file of the tables: run make_cup_fields.py")
        return
    OUT.write_text(made, encoding="ascii")


main()
