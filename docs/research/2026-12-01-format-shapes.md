# Format shapes, the format table and the format-row check (0.7.4 slice 1)

Spec: `docs/specs/2026-12-01-release-0.7.4-spec.md`, slice 1, decisions L4 to L6, L17 and L18.

The rules table is the source of every format (L4). Each format row gets a shape key. The game writes the shape key that it built for each competition and season, and the format-row check compares the two. This note is the interface that the shape slices (2 to 6) and the nation and cup slices build on.

## Shape keys

A key is one structure word, then pieces in name order, each a word or `word:N`. `src/recomp_rt/win/season_shape.h` holds the same list.

| Word | Kind | Meaning | Owner |
|---|---|---|---|
| `table` | structure | one table (a league) | |
| `split:A+B[+C]` | structure | the table splits into sections of A, B (and C) clubs | split engine (0.7.2) |
| `stages` | structure | a season of two or more stages or tournaments (Apertura and Clausura) | |
| `zones` | structure | zones of one division | |
| `groups` | structure | groups of one division | |
| `cup` | structure | a cup | |
| `comp` | structure | another competition (continental, international) | |
| `ladder:N` | piece | a promotion play-off of N clubs of the division | slice 2 |
| `playout:N` | piece | a relegation play-off or play-out of N clubs of the division | slice 2 |
| `europe:N` | piece | a play-off of N clubs for a continental place | slice 3 |
| `group:N` | piece | a play-off group of N clubs after the season | slice 4 |
| `final:N` | piece | a final or play-off of N stage or zone winners | slice 4 |
| `title:N` | piece | a title play-off or finals series of N clubs | slice 4 |
| `tiebreak` | piece | a match between clubs level on points | |
| `transition` | piece | a season of another length when the calendar moves | slice 6 |
| `rounds:N` | piece | a cup of N rounds by season | slice 5 |
| `cupgroups:N` | piece | a cup with a group stage of N groups | slice 5 |

The table side has three more structure words. `gap` is a split text that the encoder cannot read, and it matches any game structure. `not_held` and `not_played` are rows that the game must not hold. The rules report checks those (no_row, not_held, idle), so the format-row check leaves them out. `new` is an item with no row in the rules table yet, such as a cup that the game does not hold (O01 to O14).

## The table's key

`tools/seasons/make_format_table.py` gives each format row its key. A format row is every row of the rules table except the nation rules rows and the rows with no competition (comp_file `n/a`).

- A league row (a numbered tier and a league file of `tools/seasons/encode_leagues.py`) takes its structure from the encoded split: `-` is `table`, `after N: A+B, ...` is `split:A+B`, and `stages`, `zones`, `groups` and `gap` stay. The encoded play-off places give `ladder:N` (po_up) and `playout:N` (po_down). po_other gives `title`, `europe` and `tiebreak`. A row of the calendar `transition` gets the piece `transition`.
- A play-off text that the encoder reads only in part (po_status not ok) gives `ladder` or `playout` with no count. The check then compares only that the division has such places, as the rules report does.
- A play-off or play-out that only the up or down text names ("3: last direct + two play-out losers") gives `ladder` or `playout` with no count. In a split season a section of the split plays it, so the text adds nothing there.
- A play-off text that the encoder cannot read (po_status gap), or a row whose play-off text (or both its up and down texts) is unknown, gives the piece `unread`: the check compares no play-off piece of that row. A future row with unknown texts plays on the rules of an earlier row (Q248). An unknown split text gives the structure `gap`.
- A cup row (tier cup or super cup) is `cup`. Any other row is `comp`.
- A row that is not held is `not_held`. A row whose notes say "not played in the game" (Q336) is `not_played`.

The table's pieces of po_other have no count, except `group:N`, which takes the count of the ladder places it replaces (slice 4, below). A table piece with no count matches the game's piece of that word with any count.

## The game's key

At each start and end of the rules report (`RECOMP_RULES_REPORT`, `season_report.c`), the report writes one line per competition object:

    format <season> <phase> <slot> <file> <edition year> <key>

The end line also goes to the game's log (stderr) as `recomp: format 2026/27 eng_first (<name>): table ladder:4`.

With no note, the game reads the key from the object:

- A league gives `table`, or `split:A+B` while `season_split_of` plays a split. The Scottish Premier keeps the original's own split (`season_split.h`, D7) and gives `split:6+6`.
- Its promotion play-off places (+0xbf) give `ladder:N` and its relegation play-off places (+0xc0) give `playout:N`, after `season_arg_report_places`.
- A cup gives `cup`. Any other competition gives `comp`.

The check counts two or more objects of one file that hold the season's edition as `groups`, one object for each group (the Regionalliga, the CFA groups). Their `table` then matches a row of `groups`.

## The calls: one per shape

The code that sets up a shape calls one function of `season_shape.h` when it sets up a competition's edition. That is in set_up_rules or in a kind's rules step, not when the stage is drawn. The season argument is the start year of the rules row that the edition plays. For a league, that is `season_sizes_row_season(obj, file)`.

| Call | Gives |
|---|---|
| `season_shape_structure(comp, season, "stages")` | replaces the structure word (stages, zones, groups, split:A+B) |
| `season_shape_ladder(comp, season, clubs)` | `ladder:N`, in place of the places piece |
| `season_shape_playout(comp, season, clubs)` | `playout:N`, in place of the places piece |
| `season_shape_europe(comp, season, clubs)` | `europe:N` |
| `season_shape_group(comp, season, clubs)` | `group:N` |
| `season_shape_final(comp, season, clubs)` | `final:N` |
| `season_shape_title(comp, season, clubs)` | `title:N` |
| `season_shape_tiebreak(comp, season)` | `tiebreak` |
| `season_shape_transition(comp, season)` | `transition` |
| `season_shape_cup(comp, season, rounds, groups)` | `rounds:N` and, with groups, `cupgroups:N` |

A second call of one word for the same object and season replaces the first. The notes are kept only while the rules report runs, and they are not in the save. So the calls change no game state, and the base game and the same-save set do not see them.

Rules for the slices:

- The calls of 0.7.4 slice 1: the Dutch play-off (`season_ned_second.c`, the Eerste Divisie clubs of the play-off), the MLS play-off (`season_mls.c`, title), the Argentine Primera (`season_sizes_arg.c`, stages or zones, and the title knockouts or the final of the zone winners that `season_arg_stages.c` builds) and the Argentine second division in zones (`season_sizes_arg_second.c`).
- A shape slice (2 to 6) owns its words. It calls its function where its code sets up the shape, and it sets its proof items to done.
- A nation or cup slice calls a shape. It does not change one (build brief). When a shape needs a change, it tells the lead.
- A shape that the table cannot give yet (`rounds:N` of a cup needs the round table of slice 5) is added to the table side by the slice that brings it, in `make_format_table.py`, with the rows that it covers.

## The shapes of slice 4: group, final and title

Slice 4 owns `group:N`, `final:N` and `title:N`. Its proofs are P49 (the Greek promotion play-off group, 2009/10 to 2012/13) and S02 (the K League's two stages and championship, 2004 to 2006). The builders are in `src/recomp_rt/win/season_po_shapes.h`, the pure plans in `season_po_plan.h` (ctest `season_po_plan`).

The table side:

- `group:N`. A promotion play-off text with the words "promotion play-off group" (`encode_leagues.py` GROUP_PLAYOFF, `season_po_group_text`) gives po_other `group`, and `make_format_table.py` turns the row's `ladder:N` into `group:N`. Write a new row's text with those words. A relegation play-out group stays `playout:N` (a play-out of N clubs, whatever its form): the Greek play-out group of 2009/10 (P52, slice 14) is `table group:4 playout:4`.
- `title`. A championship, finals series or title play-off (po_other `title`) has no count on the table side, so the game's `title:N` of any N matches it.
- `final`. No row gives it yet. A slice that brings a final of stage or zone winners where the table says `title` keeps `title` (call `season_shape_title`). If a row must say `final`, the slice adds the words to `encode_leagues.py` and tells the lead.

The game side, for a nation slice:

| What the league plays | What to call |
|---|---|
| A promotion play-off group of the 4 places below the direct places, in a plain league (advance_stage 0x5a8f60, result 0x686940) | Nothing but the row's text: `season_playoffs.c` plays a row whose text has "promotion play-off group" as a group (two meetings, weekly from the table's end), notes `group:4`, and sends the winner up. Start points by season: a line in `divisors` of `season_po_plan.c`. |
| Any other group after the season (other places, other counts, a play-out group) | `season_po_group_make(league, index, clubs, n, start, &days)` in the league's advance_stage step, `season_po_order(stage, ...)` when it is complete, then the note: `season_shape_group` for a promotion group, `season_shape_playout` for a play-out group. |
| Stages with a table each, fed by the league's own matches | `season_po_table_make(league, index, name, matches)` at the first result of the stage, `season_po_table_add(league, match, index)` for each result. |
| A final or a knockout of 2 or 4 clubs after the stages | `season_po_knockout_make(league, index, clubs, n, semi_legs, final_legs, name)`, `season_po_knockout_winners(stage, ...)`; the honours and the continental places with `season_po_rows_swap` and `season_po_final_places`. Note `season_shape_structure(..., "stages")` and `season_shape_title(league, season, n)`. |

`season_kor_stages.c` is the worked example of the last three rows (S02): the stage count +0x2c, the stage tables, the championship in the last slot, the result codes, the honours and the AFC places. Every builder puts its stage in the stage array before +0x30 counts it, so the save holds it.

## The items and the statuses

`docs/research/2026-12-01-format-items.tsv` holds the 145 in-scope items of the item list of 19 November 2026 (L1, O15 to O30 left out), and the items X01 on that the format-row check found (lead decision of slice 1): a real format that the game does not show in its key, given to the nation slice, with the shape slice that it needs. X10 and X11 are the seasons of 2019/20 that the pandemic cut short. Columns: item, slice, status, comp_files, seasons, competition. An item covers the rows of its files in its seasons. `bra_reg_*` is a file prefix. `new (X)` names the rows of comp_file `new` whose comp is X, or whose nation and comp are X. An item with no row is a format row of its own, with the shape `new`.

| Status | The check |
|---|---|
| `open` | lists the row with its item and slice, and does not fail on it. The release fails while any row is open (L6). |
| `accepted: outside the game: <division>` | L5: accepts a difference, and lists it. |
| `done` | compares the row as any other. |

A row that no item covers has the status `check`: it must match. A slice that brings an item sets its status in the items file. The format table itself is not a file of the repo: the tool makes it from the rules table and the items file (`--out`), so slices of different nations do not touch one file.

## Running the check

Every start, every nation, every extra division, to 2027/28, four games at once:

    python3 tests/seasons/rules_report_check.py --run build/cm0102_recomp <game folder> --formats \
        --starts all --nations all --keep run-logs/<slice>/formats

`--starts all` is 2001, 2010, 2016 and 2025. With `--nations all` the run takes all six extra divisions unless `--extra` names others. The keep folder must be new. `--release` also fails on every open row (L6): the release slice runs it, a build slice does not.

A slice runs it over its own nations. `--nations` picks the leagues of the run and is also the nation filter of the check (`--format-nations` sets the filter alone). For example, slice 13:

    python3 tests/seasons/rules_report_check.py --run build/cm0102_recomp <game folder> --formats \
        --starts all --nations holland,belgium --keep run-logs/0.7.4-s13/formats

Each start writes `<keep>/<year>.log` with a summary line, `FAIL` lines and one `OPEN` line per open item. A report of an earlier run can be checked again with `rules_report_check.py <report.tsv> --formats [--last 2027] [--format-nations Holland]`. `--edit-shape <row id>=<shape>` gives one row another shape, to show that a wrong row fails. `make_format_table.py --open --slice 13` lists the open rows of a slice. The check runs with changing rules on.

The ctests `season_format_table` and `season_format_check` read the table and test the check on a report made in the test.

## Limits

- A row is compared only when the game holds an object of its edition. Whether the game holds a competition at all is the rules report's check (no_row, not_held, idle, not_in_game). The summary counts the rows that were not compared.
- With no note, the ladder and playout pieces of a league are the play-off places that the game set up (+0xbf, +0xc0), not a count of the clubs in the stage that it drew. A slice that builds a play-off calls its note when it builds, so its key says what was built.
- A cup row is `cup` until slice 5 adds `rounds:N` and `cupgroups:N` to both sides, so a cup row passes on any rounds until then. The cup items stay open meanwhile.
- If the game keeps more than 4096 notes, or a key is longer than its line, the report writes a `formatlost` line and the check fails.

## The split tables (L18)

The rules table is one file per nation in `docs/research/rules-0.6.0/`: `eng.tsv`, `sco.tsv`, `ger.tsv`, `fra.tsv`, `ita.tsv`, `spa.tsv`, `por.tsv`, `bra.tsv`, `arg.tsv`, `usa.tsv`, `aus.tsv`, `jap.tsv`, `kor.tsv`, `den.tsv`, `swe.tsv`, `gre.tsv`, `pol.tsv`, `cro.tsv`, `hol.tsv`, `bel.tsv`, `nor.tsv`, `fin.tsv`, `rus.tsv`, `tur.tsv`, `wal.tsv`, `nir.tsv`, `irl.tsv`, and `nir-irl.tsv` for the All-Ireland cups. `continental.tsv` holds the continental and international competitions (the former `uefa.tsv`, `club-world.tsv`, `int-continental.tsv` and `int-world.tsv`).

Each row keeps its id of 0.7.3. The part of the id (`hol-bel` of `hol-bel-12`) is the row's group. `tools/seasons/make_rules.py` (GROUPS) puts the groups in the order of 0.7.3, so the encoded tables of the split files equal those of 0.7.3 byte for byte. A new row in a nation file takes the id part of that file's group. Text in older docs that names a former part (`gre-pol-cro.tsv`) means the files of its nations now.

The cup table is one file per nation in `tools/seasons/cup_formats/` (`eng.tsv` holds the cups of eng_ files). `make_cups_table.py` reads every file, so `season_cups_table.c` stays the same.

The club lists (`<part>-clubs.tsv`) keep their parts. `make_clubs.py` reads the rules rows by group.
