/* Spain: the promotion play-offs of the third tier, Segunda División B and Primera Federación (0.7.4 slice 11, items
 * P19, P20 and P21; season_spa_playoffs.c). Spain's own code: no other nation calls it. */
#ifndef RECOMP_SEASON_SPA_PLAYOFFS_H
#define RECOMP_SEASON_SPA_PLAYOFFS_H

#include <stdint.h>

/* The places of a group of the form with two groups (season_divisions.c group_places) in a season whose play-off this
 * file plays (P21): 1 the group winner, *playoff 4 (2nd to 5th). 0 else (the caller keeps its places). */
int season_spa_po_group_places(int season, int *up, int *playoff);

/* The stage count +0x2c of the form with two groups (season_divisions.c group_build sets 1, the group stage): 1 plus the
 * play-off's stages in a P21 season. */
int season_spa_po_stage_count(uint32_t obj, int season);

/* After set_up_rules of the third tier (season_divisions.c group_rules): the shape notes of the season's play-off. */
void season_spa_po_note(uint32_t obj);

/* The original reads stage slots 0 to 2 of the third tier as group tables (SpaFirst::resolve_b_team_clashes 0x850970
 * at 0x8509a3..0x8509ca, SpaSecondB::get_club_array 0x8581a0). In the form with two groups slots 1 and 2 hold this
 * file's Cup_Stages in a P21 season: around such a call, hide clears them (saved gets the pointers) and show puts them
 * back. obj: the third tier's object, or 0 for the one of [0x9cf7b8]. */
void season_spa_po_hide(uint32_t obj, uint32_t saved[2]);
void season_spa_po_show(uint32_t obj, const uint32_t saved[2]);

/* 1 when a stage object is a League_Stage (type +0x43 2), the only kind of the original's group slots. */
int season_spa_po_is_group(uint32_t stage);

#endif
