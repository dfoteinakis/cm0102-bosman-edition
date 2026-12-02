#!/usr/bin/env python3
"""Portugal's third tier plays each season's real second stage (0.7.4 slices 12 and 12b; season_por_third.c).

Usage:
    python3 tests/seasons/por_third_run.py --logs <stderr.txt> [<stderr.txt> ...]
        reads the logs of format-row check runs (tests/seasons/rules_report_check.py --formats --keep) and checks the
        stages drawn in each season they hold against the real form (docs/research/2026-12-02-portugal-third-tier.md)
    python3 tests/seasons/por_third_run.py <cm0102_recomp> <game folder> --save [--year 2013] [--keep <folder>]
        a season jump with Portugal and its extra division, changing rules on: leg 0 saves 14 days after the first
        phase of the second stage is drawn (RECOMP_TEST_POR_SAVE=group), leg 1 loads the save and plays the season out
    python3 tests/seasons/por_third_run.py --self-test

Each season of a log must show every stage of its form, with the real sizes, meetings and venues, and settle with the
second stage complete. A run ends with code 0 and shows no message box of the game.
"""
import os
import re
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

TAG = "recomp: por third: "

# year: [(the text of a line, how many)] (season_por_third.c group, tie and ko4 lines; the zones' dates line comes
# once for the own table and once for each zone)
G = "drawn in slot"
WANT = {}
for y in (2001, 2002, 2003):
    WANT[y] = [("play-out group of 3 " + G, 1), ("1 meeting at neutral grounds", 1)]
for y in (2005, 2006):
    WANT[y] = [("play-off of the zone winners " + G, 1), ("final of one match at a neutral ground", 1)]
# The relegation groups: every zone club below the promotion places (14 in a zone of 20), sizes near the real ones.
WANT[2007] = [("promotion group of 6 " + G, 3), ("relegation group of", 12), ("play-off of the group winners", 1),
              ("zones' dates moved", 3)]
WANT[2008] = [("promotion group of 6 " + G, 3), ("relegation group of", 6), ("play-off of the group winners", 1),
              ("zones' dates moved", 3)]
REL_SIZES = {2007: (3, 4), 2008: (6, 7), 2013: (7, 8), 2014: (7, 8), 2015: (7, 8), 2016: (7, 8)}
REL = re.compile(r"relegation group of (\d+) drawn")
for y in (2009, 2010, 2011):
    WANT[y] = [("group of the zone winners of 3 " + G, 1)]
for y in (2013, 2014, 2015, 2016):
    WANT[y] = [("promotion group A of 8 " + G, 1), ("promotion group B of 8 " + G, 1), ("relegation group of", 6),
               ("final of the group winners " + G, 1), ("at a neutral ground", 1), ("play-out " + G, 3),
               ("zones' dates moved", 3)]
    WANT[y].append(("tie with the Segunda Liga " + G, 2) if y == 2016 else ("runners-up play-off " + G, 1))
    if y >= 2015:
        WANT[y].append(("play-out, second round " + G, 1))
for y in (2017, 2018):
    WANT[y] = [("quarter-final " + G, 4), ("semi-finals and final " + G, 1)]
WANT[2019] = [("none down (L22)", 1)]
WANT[2020] = [("promotion group A of 4 " + G, 1), ("promotion group B of 4 " + G, 1),
              ("Liga 3 qualification group of 4 " + G, 8), ("final of the group winners " + G, 1)]
for y in (2021, 2022):
    WANT[y] = [("promotion series A of 4 " + G, 1), ("promotion series B of 4 " + G, 1),
               ("relegation series of 4 " + G, 4), ("final of the series winners " + G, 1),
               ("runners-up play-off " + G, 1), ("tie with Liga Portugal 2's 16th " + G, 1)]
for y in range(2023, 2028):
    WANT[y] = [("promotion series of 8 " + G, 1), ("relegation series A of 6 " + G, 1),
               ("relegation series B of 6 " + G, 1), ("tie with Liga Portugal 2's 16th " + G, 1)]
# 2020/21 with Liga 3 next: 22 clubs stay (the six promotion clubs and the 16 qualifiers)
STAY = re.compile(r"(\d+) clubs stay for Liga 3")


def faults(log):
    """What each season of a log lacks. Pure, so that --self-test can run it on made-up logs."""
    lines = [x.split(TAG, 1)[1] for x in log.splitlines() if TAG in x]
    seasons = sorted({int(m.group(1)) for x in lines for m in [re.match(r"(\d{4}) \(edition", x)] if m})
    out = []
    for y in seasons:
        mine = [x for x in lines if x.startswith(f"{y}: ")]
        settled = [x for x in mine if "settled (" in x]
        if not settled:
            # the last season of a run ends before its second stage
            continue
        if not any("settled (the second stage is complete)" in x for x in settled):
            out.append(f"{y}: settled as {settled}")
        for text, n in WANT.get(y, []):
            got = sum(text in x for x in mine)
            if n and got != n:
                out.append(f"{y}: {got} lines with {text!r}, want {n}")
        sizes = [int(m.group(1)) for x in mine for m in [REL.search(x)] if m]
        if y in REL_SIZES and any(n not in REL_SIZES[y] for n in sizes):
            out.append(f"{y}: relegation groups of {sorted(set(sizes))}, want {REL_SIZES[y]}")
        if y == 2020 and any("Liga 3 qualification" in x for x in mine):
            stay = [int(m.group(1)) for x in mine for m in [STAY.search(x)] if m]
            if stay != [22]:
                out.append(f"{y}: clubs that stay for Liga 3 {stay}, want [22]")
        out += [f"{y}: {x}" for x in mine if "not played" in x or "cannot end" in x]
    return out, seasons


def run_logs(paths):
    failed = 0
    for p in paths:
        log = open(p, encoding="latin-1").read()
        out, seasons = faults(log)
        print(f"{p}: seasons {seasons[0] if seasons else '-'} to {seasons[-1] if seasons else '-'}: "
              f"{'PASS' if not out else 'FAIL'}")
        for x in out:
            print("  " + x)
        failed |= bool(out)
    return 1 if failed else 0


def run_save(program, game, year, keep):
    import rules_report_check as rrc
    import smoke_run
    import soak_run
    import uefa_formats_run as ufr
    work = keep or tempfile.mkdtemp(prefix="por_third_")
    leg0, leg1 = os.path.join(work, "leg0"), os.path.join(work, "leg1")
    code, _ = rrc.run(program, game, year + 1, year, None, ["Portugal"], ["portugal"], leg0, 21600,
                      {"changing_rules": "on"}, {"RECOMP_TEST_POR_SAVE": "group"}, stop_on_box=True)
    save = os.path.join(leg0, "user", smoke_run.SAVE_NAME)
    if code != 0 or not os.path.exists(save):
        print(f"FAIL save: leg 0 ended with code {code}, save {os.path.exists(save)}")
        return 1
    log0 = open(os.path.join(leg0, "stderr.txt"), encoding="latin-1").read()
    o = {"program": program, "game": game, "rules": "on", "database": None, "nations": ["Portugal"],
         "extra": ["portugal"], "start": year, "last": year + 1, "seed": 1, "timeout": 21600}
    code, _took, box = soak_run.load_leg(o, leg1, save, 0)
    log1 = open(os.path.join(leg1, "stderr.txt"), encoding="latin-1").read()
    found, _ = ufr.boxes(leg1)
    fails = []
    if code != 0 or box or found:
        fails.append(f"leg 1 ended with code {code}, box {box} {found}")
    if not any(f"{TAG}{year}: " in x and "drawn in slot" in x for x in log0.splitlines()):
        fails.append(f"leg 0 drew no stage of {year}")
    done = [x for x in log1.splitlines() if f"{TAG}{year}: settled (the second stage is complete)" in x]
    if not done:
        fails.append(f"leg 1 did not play the second stage of {year} out")
    drawn = [x for x in log1.splitlines() if f"{TAG}{year}: " in x and "drawn in slot" in x]
    print(f"save {year}: leg 1 drew {len(drawn)} later stages; {done[0] if done else 'not settled'}")
    for x in fails:
        print("FAIL save: " + x)
    if not fails:
        print("PASS")
    return 1 if fails else 0


def self_test():
    good = "\n".join([
        f"{TAG}2001 (edition 2001): form 1, stage count 4",
        f"{TAG}2001: play-out group of 3 drawn in slot 2, 1 meeting at neutral grounds, 16 days (68 to the season "
        "change): a, b, c",
        f"{TAG}2001: settled (the second stage is complete): b down, c down",
        f"{TAG}2002 (edition 2002): form 1, stage count 4",
    ])
    out, seasons = faults(good)
    assert not out and seasons == [2001, 2002], (out, seasons)
    bad = good.replace("1 meeting at neutral grounds", "2 meetings")
    assert faults(bad)[0], "a play-out of two meetings fails"
    worse = good.replace("the second stage is complete", "the nearest form")
    assert faults(worse)[0], "a nearest form fails"
    # 2008/09: 3 promotion groups of 6, 6 relegation groups of 7, the knockout, the zones' dates line 3 times.
    lines = [f"{TAG}2008 (edition 2008): form 11, stage count 13"]
    lines += [f"{TAG}2008: zones' dates moved: last round on day 52 of 2009"] * 3
    lines += [f"{TAG}2008: promotion group of 6 drawn in slot {2 + i}, 2 meetings, 70 days" for i in range(3)]
    lines += [f"{TAG}2008: relegation group of 7 drawn in slot {5 + i}, 2 meetings, 98 days" for i in range(6)]
    lines += [f"{TAG}2008: play-off of the group winners drawn in slot 11: semi-finals",
              f"{TAG}2008: settled (the second stage is complete): a up, b up"]
    assert not faults("\n".join(lines))[0], faults("\n".join(lines))
    small = "\n".join(lines).replace("relegation group of 7", "relegation group of 4")
    assert faults(small)[0], "relegation groups of 4 in 2008/09 fail"
    once = "\n".join(x for i, x in enumerate(lines) if not (1 < i < 4))
    assert faults(once)[0], "the zones' dates of one table only fail"
    print("self-test PASS")
    return 0


def main(argv):
    if "--self-test" in argv:
        return self_test()
    if argv[1:2] == ["--logs"]:
        return run_logs(argv[2:])
    if "--save" in argv:
        year = int(argv[argv.index("--year") + 1]) if "--year" in argv else 2013
        keep = argv[argv.index("--keep") + 1] if "--keep" in argv else None
        return run_save(argv[1], argv[2], year, keep)
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
