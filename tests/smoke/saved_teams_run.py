#!/usr/bin/env python3
"""Saved teams check (issue 67, src/recomp_rt/win/saved_teams.c): Save as team 1 keeps the team sheet, a pick
changes the team, Load team 1 puts the saved team back, and the save of the game keeps the team.

Usage:
    python3 tests/smoke/saved_teams_run.py <cm0102_recomp> <game folder> <out folder> [--dir <fixtures folder>]

Runs from start.sav (tests/fixtures/fixtures.py):
    classic, widescreen  own squad (Arsenal) > Assistant > Pick best team > Assistant > Save as team 1 >
                         Assistant > Pick under-21 team > Assistant > Load team 1, then one game day; the runtime
                         saves (RECOMP_SAVE_AFTER_DAYS). Screen dumps of each step in <out>/<mode>.
    reload               loads the save of the classic run, then Assistant > Load team 1.
    same-on, same-off    the same-save check: saved_teams = on and off, the drop-down opens and closes twice, then
                         one game day. The two saves must be equal byte for byte, without a saved teams part.
    gone                 Pick best team, Save as team 1, then Load team 1 with the test switch
                         RECOMP_SAVED_TEAMS_GONE=1: the saved player of slot 1 is one who is not in the squad, as
                         after a transfer. The load must take him out, put another player in, and say so in a box.
    save-only, save-dry  Pick best team, then Save as team 1, then one game day. save-dry runs with the test switch
                         RECOMP_SAVED_TEAMS_DRY: the item does nothing, but the screen is built again as after a
                         save. The saves must be equal in every part but bosman_teams.dat: saving a team changes
                         nothing in the game. (A build of the squad screen changes later days in the original too,
                         so the check needs the same builds in both runs.)

Checks, from the runtime's lines "saved teams: ...":
    - the saved slots hold 11 players or more, and the pick under-21 changed the team
    - the loaded slots (read back from the game's store) equal the saved slots, or the log names the players out
    - the save holds the part bosman_teams.dat, and the reload reads one team and loads the same slots
    - the gone run takes one player out and one in, and its box names both
    - the same-save and save-only checks above
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "fixtures"))
import fixtures  # noqa: E402
import smoke_run  # noqa: E402
import team_views_run  # noqa: E402

PART = "bosman_teams.dat"

# The items of the own squad's drop-down, 800x600, and "| x y" for widescreen, where the popup does not scale:
# Pick best team, most match-fit, under-21, Clear squad, Team views, Save as team 1, Save as team 2, Load team 1
# (once saved). The first item is at y 159 (207 in widescreen) and each item is 20.5 (20.75) pixels lower.
ASSISTANT = "click 592 135"
BEST = "click 540 159 | 928 207"
UNDER_21 = "click 540 200 | 928 248"
SAVE_1 = "click 540 262 | 928 311"
LOAD_1 = "click 540 303 | 928 352"

TOUR = team_views_run.TO_SQUAD + [
    f"1500 {ASSISTANT}",
    "3000 dump {d}/1-popup.bmp",
    f"3500 {BEST}",                         # Pick best team: the start game has no team yet
    f"5500 {ASSISTANT}",
    f"7000 {SAVE_1}",                       # Save as team 1
    "9000 dump {d}/2-saved.bmp",
    f"10000 {ASSISTANT}",
    "11500 dump {d}/3-popup-with-load.bmp",
    f"12000 {UNDER_21}",                    # Pick under-21 team
    "14000 dump {d}/4-under-21.bmp",
    f"15000 {ASSISTANT}",
    f"16500 {LOAD_1}",                      # Load team 1
    "18500 dump {d}/5-loaded.bmp",          # no box: nobody is out, the tactic is the same
    "19500 move 400 30",
]
RELOAD = team_views_run.TO_SQUAD + [
    f"1500 {ASSISTANT}",
    "3000 dump {d}/1-popup.bmp",
    f"3500 {LOAD_1}",                       # Load team 1, the team of the save
    "5500 dump {d}/2-loaded.bmp",
    "6500 move 400 30",
]
SAME = team_views_run.TO_SQUAD + [
    f"1500 {ASSISTANT}",
    "3000 press escape",
    f"4500 {ASSISTANT}",
    "6000 press escape",
    "7000 move 400 30",
]
SAVE_ONLY = team_views_run.TO_SQUAD + [
    f"1500 {ASSISTANT}",
    f"3000 {BEST}",                         # Pick best team
    f"5000 {ASSISTANT}",
    f"6500 {SAVE_1}",                       # Save as team 1 (with RECOMP_SAVED_TEAMS_DRY: nothing)
    "8000 move 400 30",
]
GONE = team_views_run.TO_SQUAD + [
    f"1500 {ASSISTANT}",
    f"3000 {BEST}",                         # Pick best team
    f"5000 {ASSISTANT}",
    f"6500 {SAVE_1}",                       # Save as team 1
    f"8500 {ASSISTANT}",
    f"10000 {LOAD_1}",                      # Load team 1: slot 1 "left the club"
    "wait box",
    "1500 dump {d}/box.bmp",
    "2500 press return",                    # Return closes the box (its Ok)
    "3500 dump {d}/after-box.bmp",
    "4500 move 400 30",
]
DAYS = team_views_run.DAYS


def slots_of(log, what):
    """The slot lists of the log lines "saved teams: <what> team 1 ...", in order."""
    return [m.group(1).split() for m in re.finditer(
        r"recomp: saved teams: " + what + r" team 1 of club \S+ team 0: slots ((?:-?\d+ ?)+) captain", log)]


def check_tour(name, code, log, save):
    problems = []
    if code != 0:
        problems.append(f"{name}: exit code {code}")
    saved, loaded = slots_of(log, "saved"), slots_of(log, "loaded")
    picked = re.findall(r"assistant picked (\d+) players \(kind 3\)", log)
    if len(saved) != 1 or len([x for x in saved[0][:11] if x != "-1"]) < 11:
        problems.append(f"{name}: expected one saved team of 11 players or more, got {saved}")
    if len(picked) != 1:
        problems.append(f"{name}: the under-21 pick did not run ({picked})")
    if len(loaded) != 1:
        problems.append(f"{name}: expected one load, got {loaded}")
    elif saved and loaded[0] != saved[0]:
        outs = re.findall(r"saved teams: (\d+) out, (\d+) in", log)
        if not outs or outs[-1][0] == "0":
            problems.append(f"{name}: the loaded slots {loaded[0]} differ from the saved {saved[0]} with no player out")
    if not os.path.exists(save):
        problems.append(f"{name}: no save")
    elif PART not in smoke_run.save_parts(save):
        problems.append(f"{name}: the save has no part {PART}")
    return problems


def run(program, game, start, mode, out, steps, options, days, env=None):
    """team_views_run.run from the save start, with more variables in env."""
    os.makedirs(out, exist_ok=True)
    work = tempfile.mkdtemp(prefix="cm0102-teams-")
    user = os.path.join(work, "user")
    os.makedirs(user)
    shutil.copyfile(start, os.path.join(user, "start.sav"))
    fixtures.write_settings(user, mode, options)
    end = "600000 quit" if days is not None else "12000 quit"   # after the last step (times count from the last wait)
    all_steps = (team_views_run.scaled(mode, out, fixtures.LOAD_STEPS) + team_views_run.scaled(mode, out, steps)
                 + [end])
    extra = {"RECOMP_SCREEN_LOG": "1", **(env or {})}
    if days is not None:
        extra["RECOMP_SAVE_AFTER_DAYS"] = str(days)
    r, _ = fixtures.run(program, game, mode, user, all_steps, extra, 1200)
    with open(os.path.join(out, "stderr.txt"), "w") as f:
        f.write(r.stderr)
    save = os.path.join(user, smoke_run.SAVE_NAME)
    kept = os.path.join(out, smoke_run.SAVE_NAME)
    if os.path.exists(save):
        shutil.copyfile(save, kept)
    for f in sorted(os.listdir(out)):
        if f.endswith(".bmp") and shutil.which("sips"):
            subprocess.run(["sips", "-s", "format", "png", os.path.join(out, f), "--out",
                            os.path.join(out, f[:-4] + ".png")], capture_output=True)
    shutil.rmtree(work, ignore_errors=True)
    return r.returncode, r.stderr, kept


def main(argv):
    args = argv[1:]
    folder = fixtures.DEFAULT_DIR
    if "--dir" in args:
        i = args.index("--dir")
        folder = args[i + 1]
        del args[i:i + 2]
    if len(args) != 3:
        print(__doc__)
        return 2
    program, game, out = (os.path.abspath(a) for a in args)
    start = os.path.join(folder, "start.sav")
    jobs = {
        "classic": ("classic", TOUR + DAYS, [], 1),
        "widescreen": ("widescreen", TOUR + DAYS, [], 1),
        "same-on": ("classic", SAME + DAYS, [("saved_teams", "on")], 1),
        "same-off": ("classic", SAME + DAYS, [("saved_teams", "off")], 1),
        "save-only": ("classic", SAVE_ONLY + DAYS, [], 1),
        "save-dry": ("classic", SAVE_ONLY + DAYS, [], 1, {"RECOMP_SAVED_TEAMS_DRY": "1"}),
        "gone": ("classic", GONE, [], None, {"RECOMP_SAVED_TEAMS_GONE": "1"}),
    }
    with ThreadPoolExecutor(len(jobs)) as pool:
        futures = {name: pool.submit(run, program, game, start, job[0], os.path.join(out, name), *job[1:])
                   for name, job in jobs.items()}
        results = {name: f.result() for name, f in futures.items()}
    problems = []
    for name in ("classic", "widescreen"):
        problems += check_tour(name, *results[name])

    # The reload: the classic run's save, then Load team 1.
    first = results["classic"][2]
    if os.path.exists(first):
        code, log, _ = run(program, game, first, "classic", os.path.join(out, "reload"), RELOAD, [], None)
        if code != 0:
            problems.append(f"reload: exit code {code}")
        if "saved teams: 1 read from the save" not in log:
            problems.append("reload: the save's team was not read")
        loaded, saved = slots_of(log, "loaded"), slots_of(results["classic"][1], "saved")
        if len(loaded) != 1 or not saved:
            problems.append(f"reload: expected one load, got {loaded}")
        elif loaded[0] != saved[0] and not re.search(r"saved teams: [1-9]\d* out", log):
            problems.append(f"reload: the loaded slots {loaded[0]} differ from the saved {saved[0]} with no player out")

    code, log, _ = results["gone"]
    if code != 0:
        problems.append(f"gone: exit code {code}")
    if not re.search(r"saved teams: 1 out, 1 in, 0 empty", log):
        problems.append("gone: expected 1 player out and 1 in")
    if not re.search(r"saved teams box: Out: .+ \(left the club\)\. In: .+\.", log):
        problems.append("gone: the box does not name the player out and the player in")
    if "script reached box" not in log:
        problems.append("gone: no box")

    on, off, only, dry = (results[n][2] for n in ("same-on", "same-off", "save-only", "save-dry"))
    if not all(os.path.exists(s) for s in (on, off, only, dry)):
        problems.append("same-save: a run made no save")
    else:
        if open(on, "rb").read() != open(off, "rb").read():
            problems.append("same-save: the saves with saved_teams on and off differ")
        if PART in smoke_run.save_parts(on):
            problems.append(f"same-save: a game with no saved team has the part {PART}")
        if "dry save of team 1" not in results["save-dry"][1]:
            problems.append("save-dry: the dry save did not run")
        a, b = smoke_run.save_parts(dry), smoke_run.save_parts(only)
        if PART not in b or PART in a:
            problems.append(f"save-only: expected the part {PART} only in the save-only run")
        b.pop(PART, None)
        diff = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
        if diff:
            problems.append(f"save-only: saving a team changed the parts {diff[:10]}")
    for p in problems:
        print("FAIL:", p)
    print("saved teams: " + ("FAIL" if problems else "all checks passed") + f" (dumps in {out})")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
