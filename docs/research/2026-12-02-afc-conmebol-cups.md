# Asian and South American club cups (0.7.4 slice 27, items C24 to C28, issue 193)

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 27. Rows: `docs/research/rules-0.6.0/continental.tsv` (comp `asian_champions`, `acl_two`, `libertadores`, `sudamericana`, `recopa`). Code: `src/recomp_rt/win/season_club_groups.c` (formats and dates, no game memory), `season_acl_groups.c` (the AFC Champions League object), `season_club_cups.c` (ACL Two, the Sudamericana, the Recopa), `season_cup_groups.c` (the cup group engine of 0.6.0), `season_club_editions.c` (the Sudamericana's knockout rounds). Tests: ctest `season_club_groups`, the format-row check over AFC and CONMEBOL. Addresses are of the original 3.9.68. "Inference" marks a statement that the code does not prove.

## 1. One engine for the group stages

The AFC Champions League (class AsiaClubChamp, a Cup) and the World_Club_Cup objects of ACL Two and the Copa Sudamericana are Cup classes. So the cup group engine of 0.6.0 (`season_cup_groups.c`) plays their group stages: an optional first stage (the cup's own round table), groups (League_Stage), then a knockout (Cup_Stage). The generic Cup slots already reach the engine for World_Club_Cup (vtable 0x971250: slot 10 0x5a8f60, slot 12 0x519a90, slot 6 0x51fc00, slot 37 0x518790; all wrapped for the engine in `season_uefa_cup.c` and `season_uefa_qual.c`).

`season_cup_groups(file, season)` (`season_cups_more.c`) asks `season_club_groups_make` for these files. The format comes from a row of `season_club_groups.c` and the dates are made from it: the group match days from the first day at a fixed step, moved off the FIFA days (`season_club_meets_duty`); the knockout rounds evenly from 14 days after the last group match day to the final.

Two additions to the engine (`SeasonCupGroups`, trailing fields, 0 for every older row):

- `bye_kind` 1: the bye is the holder (the last winner in the history rows of the cup's record, [0xae23d4], rows of 0x1a bytes, 0x4afce0).
- `extra_kind` 1: the third places of the Copa Libertadores groups join the knockout after the group winners (`season_club_groups_extra`, `season_club_cups.c`).

## 2. AsiaClubChamp (C24)

Facts read in 3.9.68:

| Fact | Address |
|---|---|
| Constructor: +0x2c = 4, +0x30 = -1; select_qualified_clubs, build_team_table, create_round_table (vtable +0x3c, stage -1, &+0x3c), create_second_zone_cup_stage, free of +0xb2, map_fixture_tree, rank_teams | 0x40aae0, 0x40b950, 0x40b620, 0x40ae90, 0x40bec0, 0x40acb1 |
| +0xb2: 32 Club pointers, West 0 to 15, East 16 to 31 | 0x40b6ca, 0x40bf33 |
| build_team_table: +0x3e = 16, team list +0xa7 of the first 16 (6 bytes a club) | 0x40b620 |
| start_new_season: frees the season, +0x30 = -1, +0x40 + 1, then 0x40b950, 0x40b620, slot 35 0x40d800, slot 37, 0x40bec0, slot 23 | 0x40b700, 0x40b7e1 |
| Own slots that read stages by fixed place: advance_stage (10), honours (12, shared with AfricanNations), staff records (17), fate text (18), rank_teams (23) | 0x40c070, 0x401b90, 0x40c5b0, 0x40b460, 0x40c720 |
| +0x40 is the start year Y of the season; the original's groups play in March of Y + 1 | 0x831d45, 0x40ae90 |

In a season with a group format the wraps of `season_acl_groups.c` give the team list of the format's club count (the holder, the AFC places of Japan, South Korea and Australia, then West and East in turn, then Asian clubs of the highest reputation for 40 clubs), one own round (the qualifying of 2002/03, or one round on the group draw day that the cup never plays), and the engine's stages. create_second_zone_cup_stage and rank_teams do not run. The honours come from the knockout stage, the staff records and fate text from the Cup and Comp (0x519890, 0x48c6d0), as `season_cup_groups.c` does for the EFL Trophy.

## 3. The Sudamericana (C27)

- 2003 to 2007 (rows 2003/04 to 2007/08): national sections. 12 clubs of Argentina (4) and Brazil (8) in ties of one nation (bit 0x200 of the round's +0x0d keeps the list's pairs), then a first stage with the other clubs, then a last 16 with the clubs of the highest reputation (the rows' Boca Juniors, River Plate and the holder). `season_club_sud_plan`.
- 2017 to 2020 (rows 2016/17 to 2019/20): 44 clubs in the first stage, 10 Copa Libertadores clubs in the second (32 clubs). The last 10 places of the club list get, on the day before the second stage's draw, the 8 Libertadores group third places and the 2 losers of its last qualifying stage (`season_liber_qual_losers`, C26). Until then they hold the South American clubs of the highest reputation that play in neither cup.
- 2021 on (rows 2020/21 on): a first stage of 32 clubs in ties of one nation (all but Argentina and Brazil), 16 clubs straight to 8 groups of 4 (12 of Argentina and Brazil and the 4 losers of the Libertadores' last qualifying stage, D11), the group winners and the 8 Libertadores third places to the round of 16.

Libertadores reads (`season_club_groups_extra`): group A is the object (League base, vtable 0x968bf4), groups B to H are stage slots 0 to 6 at +0xc (create_group_stage 0x4c3b10), the knockout slot 7 (0x4c3d10). The groups are complete when +0x30 is 7 and slot 7 is made (0x4c3aff, 0x4c3e9e). Row 2 of each table through League::get_table_row 0x6826d0 (thiscall (index), ret 4). The last group round is 1 April (0x4c3326..0x4c3334), before the Sudamericana's last 16 in every row.

## 4. The Recopa (C28)

The rows of 2005/06 to 2013/14 give "points, then goal difference, then penalties, no extra time" over two legs. Over two legs that rule gives the same winner as the aggregate score with no away goals and no extra time: level points come from a win each (the goal difference is the aggregate) or two draws (a level aggregate). The Recopa's two-leg round already has these flags: +0x0d = 4 (no away goals), +0x0f = 1 (penalties, no extra time), so the second leg plays 5 (`season_club_cups.c` round_table, as the Libertadores 0x4c343e..0x4c346a; flag bits: `2026-10-17-cup-round-record.md` section 2). No code change.

## 5. Decisions (lead decisions of the slice, recorded for Max)

- D1. Group stages run on the cup group engine of 0.6.0 (one engine for every cup with groups).
- D2. Shape keys: `make_format_table.py` gives the rows of `asian_champions`, `acl_two` and `sudamericana` with a group or league stage `comp cupgroups:N rounds:K` (N from "N groups of", no count when the text gives none or for a league stage; K from the first knockout round that the text names: round of 16 4, quarter-finals 3, semi-finals 2, no count when it names none). The game notes `season_shape_cup` only for these objects.
- D3. C28 needs no change (section 4).
- D4. The Libertadores keeps its original dates (start 15 January, groups 25 February to 1 April).
- D5. The AFC Champions League of a calendar year (2004 to 2022) plays its groups on their real days in Y + 1 and its knockout to mid-August of Y + 1. The Asia entry starts the next edition on 28 August, so the real autumn knockout cannot fit.
- D6. The ACL Elite league stage (2024/25 and 2025/26: two sections of 12, 8 games each) plays as 3 groups of 8 meeting once (7 games), the first five of each and the best sixth to a round of 16. From 2026/27 (a league stage of 32): 4 groups of 8 meeting once (7 games), the first four of each. The engine plays groups of at most 10 clubs and 10 match days.
- D7. The Sudamericana from 2023 plays the form of 2021 and 2022: the group winners and the Libertadores third places to the round of 16. The real form adds a play-off round of the group runners-up against those third places.
- D8. The West and East zones of the AFC draw (2002/03 to 2023/24) are not played: all Asian clubs are drawn together. Two clubs of one nation do not meet in a group when a group without their nation is free (all three cups, as the real draws).
- D9. ACL 2004 to 2008: the holder (from the history rows) goes straight to the quarter-finals (a bye), the other clubs play 6 or 7 groups. The row of 2006/07 counts 27 clubs; the slice plays 29 (7 groups of 4 and the holder), which has no checked source.
- D10. The Sudamericana's national sections (2003 to 2007, rows 2003/04 to 2007/08) are one plan for every edition: 12 clubs (Argentina 4, Brazil 8) in ties of one nation, a first stage, then a last 16. The Brazilian groups of 2003 (row 2003/04) and the Brazilian third stage of 2004 are not played. The item list says sections to 2008; the row of 2008/09 has none, and the rows hold.
- D11. Until C26 brings the Libertadores qualifying, its losers' places in the Sudamericana (2 in the second stage of 2017 to 2020, 4 in the groups from 2021) go to the South American clubs of the highest reputation that play in neither cup.

## 6. Not done in this slice

- C26 (Libertadores qualifying) stays open. Design for the next session: a new competition (a World_Club_Cup knockout in entry 5, a new record) that plays the qualifying rounds from 16 January to 20 February (2002 and 2003: 4 clubs; 2005 to 2016: 12 clubs, 6 winners; 2017 on: 19 clubs in three stages, 4 winners); the seeding wrap (0x4c6430) marks its clubs; the Libertadores' select date +0xb6 (set_up_rules 0x4c3890, 0x4c392a) moves to after it; the winners get the Libertadores mark before select_qualified_clubs 0x4c3f40 (which needs exactly 32, box at 0x4c3fe2); the last stage's losers join the Sudamericana. `season_liber_qual_losers` is the hook for the Sudamericana.
- The 2004 Libertadores of 9 groups (row 2003/04) plays 8 groups.
- Dates. The rows of `season_club_groups.c` take a first group day, a first-stage day or a final that the rules row does not give from memory or inference, with no checked source (the AFC group days of 2010 to 2016, most Sudamericana first-stage, group and final days, every match-day step). Each needs a source before its item is done.
- C24, C25 and C27 stay open: D5 to D8, D10 and D11 are nearer forms, and the 2016 and 2025 starts have not run on the head build. The key gives a league stage no count, so it does not show D6.
