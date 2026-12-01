#!/usr/bin/env python3
"""Finals that wait for the idle year 2200 move to their next edition at load (issue 207, src/recomp_rt/win/
season_intl.c repair_idle).

Usage:
    python3 tests/seasons/intl_idle_load_run.py <cm0102_recomp> <game folder> [--keep <folder>]

The save: RECOMP_INTL_IDLE_SAVE, else test-fixtures/intl-idle-2028.sav, the July 2028 save of a Tier A game (the
3.9.68 data, start 2026, all nations, changing rules on, seed 1; tests/seasons/soak_run.py with RECOMP_TIER_A=1).
Its World Cup holds 2030, the Africa Cup of Nations 2029 and the Asian Cup 2031, none drawn yet, and its
Confederations Cup holds 2999. The run writes 2200 into the year +0x40 of these three finals (the state of a build of
0.6.1 or older, whose finals waited for 2200 after their table), loads the copy, plays 3 days and saves.

Up to 0.7.3 the load moved a final at 2200 only when the Confederations Cup waited at 2200 too. A save whose
Confederations Cup held another year kept its finals at 2200 for good: the World Cup draw on 27 December 2199 and
only friendlies (issue 207, a 0.7.2 game in February 2035).

The checks: no message box; the log says each of the three moved ("held 2200, now its edition of"); the draw check of
tests/seasons/future/history_check.py (draw-date) finds no fault in the new save, and the three hold their real next
editions: the World Cup 2030, the Africa Cup of Nations 2029 and the Asian Cup 2031.
"""
import os
import re
import shutil
import struct
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "future"))
sys.path.insert(0, os.path.join(ROOT, "tools", "save"))
import soak_run  # noqa: E402
import history_check  # noqa: E402
import savfile  # noqa: E402

FIXTURES = "/Users/max/Projects/cm0102/test-fixtures"
IDLE = 2200
# The finals made to wait, by the name of their save part, and the edition each must hold after the load.
FINALS = {"FIFA World Cup": 2030, "Africa Cup of Nations": 2029, "AFC Asian Cup": 2031}
MOVED = re.compile(r"recomp: season intl: a save of 0\.6\.1 or older: (\w+) held 2200, now its edition of (\d+)")
CLASSES = {"world_cup": "FIFA World Cup", "african_nations": "Africa Cup of Nations", "asia_nations": "AFC Asian Cup"}


def make_idle(src, dst):
    """Writes the save src with the year of each final of FINALS at IDLE to dst. Returns the parts changed."""
    sav = savfile.Sav(src)
    changed = []
    for m in sav.real_members():
        part = re.match(r"^(.*)_\d+\.tmp$", m.name)
        if not part or part.group(1) not in FINALS:
            continue
        data = bytearray(sav.read_member(m.name))
        found = history_check.DRAW.search(bytes(data))
        if not found:
            continue
        struct.pack_into("<h", data, found.start(4), IDLE)
        sav.write_member(m.name, bytes(data))
        changed.append(part.group(1))
    sav.save(dst)
    return changed


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    keep = os.path.abspath(soak_run.arg(argv, "--keep")) if "--keep" in argv else tempfile.mkdtemp(prefix="intl-idle-")
    save = os.environ.get("RECOMP_INTL_IDLE_SAVE", os.path.join(FIXTURES, "intl-idle-2028.sav"))
    if not os.path.isfile(save):
        print(f"intl_idle_load_run.py: no save {save}")
        return 2
    work = os.path.join(keep, "run")
    if os.path.exists(work):
        print(f"intl_idle_load_run.py: {work} exists; use a new --keep folder")
        return 2
    os.makedirs(keep, exist_ok=True)
    idle = os.path.join(keep, "idle.sav")
    changed = make_idle(save, idle)
    fails = [f"{name}: no part with its year in the save" for name in FINALS if name not in changed]
    o = {"program": os.path.abspath(argv[1]), "game": os.path.abspath(argv[2]), "last": 2100, "seed": 1, "rules": "on",
         "database": None, "timeout": 3600}
    code, took, box = soak_run.load_leg(o, work, idle, 3)
    log = open(os.path.join(work, "stderr.txt"), encoding="latin-1").read()
    if box:
        fails.append(f"message box: {box}")
    moved = {CLASSES.get(c, c): int(y) for c, y in MOVED.findall(log)}
    for name, year in FINALS.items():
        if moved.get(name) != year:
            fails.append(f"{name}: the log says {moved.get(name, 'nothing')}, not that it moved to {year}")
    out = os.path.join(work, "user", soak_run.smoke_run.SAVE_NAME)
    if not os.path.exists(out):
        fails.append(f"no save after the load (exit code {code})")
    else:
        game = history_check.Game(out)
        names = {cid: game.comps[cid]["name"] for cid in game.draws}
        held = {names[cid]: d[0] for cid, d in game.draws.items()}
        for name, year in FINALS.items():
            if held.get(name) != year:
                fails.append(f"{name}: the save holds {held.get(name)}, not {year}")
        rules = history_check.Rules(os.path.join(HERE, "future", "competitions.tsv"),
                                    os.path.join(HERE, "future", "history_names.tsv"))
        fails += [f"{c} {n} {y}: {d}" for c, n, y, d in history_check.draw_dates(game, rules)]
        os.remove(out)
    shutil.rmtree(os.path.join(work, "user"), ignore_errors=True)
    for f in fails:
        print("FAIL  " + f)
    print(f"{'ok  ' if not fails else 'FAIL'}  intl idle load: {', '.join(changed)} set to {IDLE}, loaded and saved "
          f"in {took:.0f} s (work folder {keep})")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
