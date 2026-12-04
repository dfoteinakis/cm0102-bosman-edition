# Saved teams: the team sheet of the original

Research for saved teams (request: maxevans60/cm0102-bosman-edition issue 67). The runtime file is `src/recomp_rt/win/saved_teams.c`. All addresses are in the original, 3.9.68. The facts below come from the disassembly of `clean-3968/cm0102.exe`.

## Summary

- The original keeps the whole team sheet of a club team in one selection record of 0x91 bytes.
- Two functions of the original copy this record out and write it back. The match code uses them for each side.
- The record holds staff ids, not addresses. A copy stays valid after a save and a load of the game.
- A saved team is a copy of this record. A load writes the copy back with the original's own function.

## The selection record

The tactics store is `[0xde1d08]`. Its table of selection records starts at the pointer `[store +0x601]`. One record is 0x91 bytes. The record of a club team is at `[store +0x601] + index * 0x91`.

`Tactics::get_club_tactics_index` 0x8982b0 (thiscall, (club, team), ret 8) gives the index. For team 0 it returns `[club +0]` (0x8983e0). For another team of a human manager's club, it gives a private index after the club rows (0x89833c..0x898372).

| Offset | Size | Content | Read by |
|---|---|---|---|
| +0x02 | 20 x u32 | The 20 slots: the 11, then the subs. A staff id, or -1 for an empty slot. | `get_selected_player` 0x8968f0 (0x896985) |
| +0x52 | u32 | The staff id of the captain | `get_captain` 0x8976a0 (0x897750) |
| +0x56 | 2 x u32 | The staff ids of the first and second playmaker | `get_playmaker` 0x897dc0 (0x897e44) |
| +0x5e | 10 x u32 | The set piece takers: 5 roles x 2 choices, at (role * 2 + choice) * 4 | `get_set_piece_taker` 0x897990 (0x897a37, 0x897a47) |
| +0x86 | 11 x u8 | The slot of the taker of each of the 11 penalty shootout kicks | `get_shootout_taker_slot` 0x898040 (0x8980c2) |

The captain, the playmakers and the set piece places lie one after the other, from +0x52 to +0x85.

A staff id gives the staff record at `[0xae23bc] + id * 0x6e`. The player data pointer of that record is at +0x61 (0x89699f..0x8969a6).

## Copy and write back

| Function | Call | Effect |
|---|---|---|
| `Tactics::copy_selection_record` 0x8983f0 | thiscall (club, buffer, team), ret 0xc | Copies the 0x91 bytes of the record to buffer (0x898491..0x8984b5). Returns 1, or 0 when 0x8982b0 gives -1. |
| `Tactics::store_selection_record` 0x8984d0 | thiscall (club, buffer, team), ret 0xc | Copies the 0x91 bytes of buffer into the record (0x898585..0x8985a9). Returns 1, or 0 for an index out of range (`[store +0x605]`, 0x898571). |

Each function shows the assert box of tactics.cpp for a null club (0x898401, 0x8984e1). The runtime never passes a null club.

The match code is the only caller of each function. `MATCH_MAN` copies the record into the side at +0x3f (0x6dbaf3..0x6dbafc). After the match it writes the side's copy back (0x6dbb59..0x6dbb6c). For a reserve side of a human club, it writes back only when 0x600a50 and 0x5fd480 allow it (0x6dbb24..0x6dbb57).

## A player who leaves

`get_selected_player` 0x8968f0 empties a slot when the player has no player data (0x8969a6..0x8969b1). When `0x53b900(club)` is not 0, it also empties a slot when the club at staff +0x24 does not match the club at +0x53 (0x8969c3..0x8969fe). The meaning of 0x53b900 is not known.

The function map names 0x896c60 `remove_player_from_selection`: it removes a player from every slot, and from the key player and set piece places. The runtime calls it for a national squad (season_national_fill.c). A saved copy of the record is outside the store, so this function never cleans it. So the load of a saved team removes each player who is not in the club's squad (club +0xd7) from every place: slot, captain, playmaker, set piece.

## The undo copy

`clear_or_restore_selection` 0x896fe0 keeps one undo copy of the selection for each human player (the "Undo clear" item). With the arguments (club, team, 0, 1), it drops the undo copy, as the picks of the Assistant do (picker.c, store). The load of a saved team drops it too. So "Undo clear" cannot put an older team back over the loaded team.

## Where the runtime keeps the saved teams

The runtime keeps the saved teams in its own memory. A save of the game holds them in the part `bosman_teams.dat`. The runtime adds the part at the last part of the save (`save_fifa_transfer_rules` 0x8395b0), as it adds the season part. The original opens a part only by its exact name (zopen 0x9326e0). It extracts only the parts whose names end in .tmp (0x82acbc). So the original never reads this part (docs/research/2026-10-17-season-save-part.md).

A game with no saved team writes no part. Its save is the same as a save of a build without saved teams.

## Not known

- The meaning of 0x53b900 in `get_selected_player`.
- Whether a box of 0x5e8290 on the host shows on the screen of a joiner in a network game. A load of a saved team shows a box only when a player is out or the tactic is different.
