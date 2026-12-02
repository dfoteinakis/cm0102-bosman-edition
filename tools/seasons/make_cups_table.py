#!/usr/bin/env python3
"""Makes src/recomp_rt/win/season_cups_table.c from tools/seasons/cup_formats/<nation>.tsv (0.6.0 slice 21).

Usage:
    python3 -I tools/seasons/make_cups_table.py            write season_cups_table.c
    python3 -I tools/seasons/make_cups_table.py --check    exit 1 when season_cups_table.c is not the file that
                                                           the files of cup_formats/ would give

The cup table (one file per nation since 0.7.4, L18: cup_formats/eng.tsv) has one row for each cup and season
in which the format of its rounds changes. The facts come
from the "format" column of the cup rows of the rules table (docs/research/rules-0.6.0/<part>.tsv). Columns:
    file      the source file of the cup class of the original (eng_fa_cup, as comp_file in the rules table)
    season    the start year of the first season of the format (2016 for 2016/17), from 2002 on: the base game
              (2001/02) keeps the original's rounds
    rounds    a type row: how many rounds the class makes (cup+0x3c). The game applies the row only when the cup
              holds this many rounds, so a wrong class stops at run time with a log line and does nothing. For
              ita_cup and hol_cup (League classes) it is the round count of the knockout stage that
              create_schedule writes (5 at 0x63ed91, 6 at 0x5f381d; slice 21b).
              An engine row: the rounds of the season, 2 to 16 (0.7.4 slice 5, the cup engine).
    types     one word for each round, first round first: the way the round is played
                  .   keep the round as the original makes it (an engine row: the class's round at the same
                      distance from the final, or its first round for a round before them)
                  E   single match, extra time then penalties on the day, no replay
                  P   single match, penalties after 90 minutes, no replay
                  R   single match, a level match is replayed once (the replay has extra time and penalties)
                  RP  as R, a level replay goes straight to penalties
                  L   two legs, away goals count (extra time and penalties after the second leg)
                  LN  two legs, no away goals rule (extra time and penalties after the second leg)
                  LP  two legs, no away goals rule, penalties after the second leg, no extra time
                  LH  two legs, away goals count only after extra time (the League Cup rule)
    entry     (0.7.4 slice 5; a file may leave the column out, then every row is a type row)
              "-": a type row, the class's round table with the types above.
              Numbers, one for each round: an engine row. The cup engine (src/recomp_rt/win/season_cup_engine.c)
              builds the round table of the season: round r takes entry[r] new clubs, the weakest first, besides
              the winners of round r - 1. Every round must hold an even number of clubs and the last round 2.
              The sum is the entrant count. A Cup class keeps its own entrant count, so the sum must be the
              class's (BelFaCup 112); the Coppa Italia and the KNVB Cup take any count, from their own list and
              the nation's other clubs.
    sentence  the news sentence of the change, plain words (no "<" and no "%")
A row holds the whole format of its cup from that season on: the game takes the latest row of a cup that is not
later than the season. The round fields that the types set are in src/recomp_rt/win/season_cups.c and in
docs/research/2026-10-17-cup-round-record.md. The engine and its rows: docs/research/2026-12-01-format-shapes.md
(section "The cup engine"). A bad row stops the tool with exit code 1.
"""
import csv
import glob
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
SRC = os.path.join(HERE, "cup_formats")     # one file per nation (0.7.4 slice 1, L18)
OUT = os.path.join(ROOT, "src", "recomp_rt", "win", "season_cups_table.c")
WORDS = {".": ".", "E": "E", "P": "P", "R": "R", "RP": "S", "L": "L", "LN": "N", "LP": "Q", "LH": "H"}
# The cup classes whose create_round_table the game wraps (src/recomp_rt/win/season_kind_cups.c).
CLASSES = {"eng_fa_cup", "eng_cc_cup", "eng_fa_trophy", "sco_fa_cup", "bel_fa_cup", "fra_cup", "fra_lge_cup", "nor_cup",
           "spa_cup", "tur_cup", "rus_cup", "ita_cup", "hol_cup",
           "den_cup", "jap_emp_cup", "jap_j_cup"}   # 0.7.4 slice 23
FIRST, LAST = 2002, 2099
HEADER = ["file", "season", "rounds", "types", "sentence"]
HEADER_ENTRY = ["file", "season", "rounds", "types", "entry", "sentence"]
ENGINE_MAX = 16             # SEASON_CUP_ENGINE_MAX in season_cups.h
# The classes whose season the engine can build (season_cup_engine.c), with the entrant count of a Cup class (it keeps
# its own count: BelFaCup::collect_entrants 0x41d8d0 fills 112 places) or None (the League classes take any count).
ENGINE_COUNT = {"bel_fa_cup": 112, "ita_cup": None, "hol_cup": None,
                # 0.7.4 slice 23: the sum of +0x1c (new clubs) of each class's create_round_table
                "den_cup": 92,          # DenCup 0x550c70: 64, 8, 8, 6, 6 (0x550d7f..0x550f54)
                "rus_cup": 48,          # RusCup 0x7e9530: 32, 16 (select_entrants 0x7e99a0 fills 48)
                "tur_cup": 64,          # TurCup 0x8fc670: 36, 10, 18 (collect_entrants 0x8fcb90 fills 64)
                "jap_emp_cup": 80,      # JapEmpCup 0x661ff0: 64, 0, 16 (collect_entrants 0x6624f0 fills 80)
                }


def engine_error(entry, rounds):
    """None when the entry list is a knockout of `rounds` rounds, else the reason (season_cup_engine_check in C)."""
    if len(entry) != rounds:
        return f"entry must be {rounds} numbers"
    if not 2 <= rounds <= ENGINE_MAX:
        return f"an engine row has 2 to {ENGINE_MAX} rounds"
    if entry[0] < 2:
        return "the first round must take 2 clubs or more"
    carry = 0
    for r, e in enumerate(entry):
        teams = carry + e
        if teams < 2 or teams % 2:
            return f"round {r + 1} holds {teams} clubs: a round needs an even number, 2 or more"
        carry = teams // 2
    if carry != 1:
        return f"the last round holds {2 * carry} clubs, not 2"
    return None


def engine_rows():
    """{file: [(season, rounds, [entry])]} of every row of the cup table, sorted by season; entry [] for a type row.
    make_format_table.py reads it for the rounds:N piece of a cup row. A bad row stops it as it stops text()."""
    text()
    out = {}
    for _, r in read_files():
        entry = [int(w) for w in r["entry"].split()] if r.get("entry", "-") not in ("-", None) else []
        out.setdefault(r["file"], []).append((int(r["season"]), int(r["rounds"]), entry))
    for v in out.values():
        v.sort()
    return out


def fail(text):
    raise SystemExit("make_cups_table.py: " + text)


def read_files():
    """[(where, row)] of every file of SRC, the files sorted by name. A file holds the cups of its nation only (the
    nation is the first word of the class file: eng_fa_cup is in eng.tsv)."""
    out = []
    for path in sorted(glob.glob(os.path.join(SRC, "*.tsv"))):
        name = os.path.basename(path)
        with open(path, newline="", encoding="utf-8") as f:
            rows = list(csv.DictReader(f, delimiter="\t"))
        if not rows or list(rows[0].keys()) not in (HEADER, HEADER_ENTRY):
            fail(f"cup_formats/{name}: the first line must name {', '.join(HEADER_ENTRY)} (or the same without entry)")
        for n, r in enumerate(rows, 2):
            if r["file"] and r["file"].split("_")[0] != name[:-4]:
                fail(f"cup_formats/{name} line {n}: {r['file']} is a cup of another nation's file")
            out.append((f"cup_formats/{name} line {n}", r))
    if not out:
        fail(f"no rows in {SRC}")
    return out


def text():
    out = []
    seen = set()
    for where, r in read_files():
        if None in r.values() or None in r:
            fail(f"{where}: a row needs the columns of the first line, separated by tabs")
        if r["file"] not in CLASSES:
            fail(f"{where}: {r['file']!r} is not a cup class that the game wraps; the classes are "
                 f"{', '.join(sorted(CLASSES))} (add the wrap in season_kind_cups.c first)")
        if not r["season"].isdigit() or not FIRST <= int(r["season"]) <= LAST:
            fail(f"{where}: the season must be a start year from {FIRST} to {LAST}")
        if not r["rounds"].isdigit() or not 1 <= int(r["rounds"]) <= 32:
            fail(f"{where}: bad rounds {r['rounds']!r}")
        entry = []
        if r.get("entry", "-") != "-":
            if not r["entry"].strip() or not all(w.isdigit() for w in r["entry"].split()):
                fail(f"{where}: entry must be - or numbers")
            entry = [int(w) for w in r["entry"].split()]
            if r["file"] not in ENGINE_COUNT:
                fail(f"{where}: the engine cannot build {r['file']}; the classes are {', '.join(sorted(ENGINE_COUNT))}")
            why = engine_error(entry, int(r["rounds"]))
            if why:
                fail(f"{where}: {why}")
            want = ENGINE_COUNT[r["file"]]
            if want is not None and sum(entry) != want:
                fail(f"{where}: the class holds {want} clubs, the entry sums to {sum(entry)}")
        words = r["types"].split()
        if len(words) != int(r["rounds"]) or any(w not in WORDS for w in words):
            fail(f"{where}: types must be {r['rounds']} words of {' '.join(WORDS)}")
        s = r["sentence"]
        if not s or not s.isascii() or any(c in s for c in '"\\<%') or len(s) > 200:
            fail(f"{where}: the sentence must be plain ASCII text of at most 200 characters without a quote, "
                 f"backslash, < or %")
        key = (r["file"], int(r["season"]))
        if key in seen:
            fail(f"{where}: a second row for {r['file']} in {r['season']}")
        seen.add(key)
        out.append((r["file"], int(r["season"]), int(r["rounds"]), "".join(WORDS[w] for w in words), entry, s))
    out.sort()
    lines = [
        "/* The round formats of the domestic cups by season (season_cups.h). Made by tools/seasons/make_cups_table.py",
        " * from tools/seasons/cup_formats/. Do not edit by hand: change the table and run the tool. */",
        '#include "season_cups.h"',
        "",
        "const SeasonCupRow season_cup_rows[] = {",
    ]
    for file, season, rounds, types, entry, s in out:
        numbers = ", ".join(map(str, entry or [0]))
        lines.append(f'    {{"{file}", {season}, {rounds}, "{types}", {{{numbers}}}, "{s}"}},')
    lines += ["};", f"const int season_cup_row_count = {len(out)};", ""]
    return "\n".join(lines)


def main(argv):
    want = text()
    if "--check" in argv:
        have = open(OUT, encoding="utf-8").read() if os.path.exists(OUT) else ""
        if have != want:
            print("season_cups_table.c is not the file that cup_formats/ gives: run make_cups_table.py")
            return 1
        print("season cups table matches cup_formats/")
        return 0
    with open(OUT, "w", encoding="utf-8") as f:
        f.write(want)
    print("wrote " + OUT)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
