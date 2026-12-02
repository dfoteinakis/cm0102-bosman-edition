/* The Croatian promotion play-offs of two groups, 2001/02 to 2005/06 (0.7.4 slice 14, item P47): season_cro_po.c. */
#ifndef RECOMP_SEASON_CRO_PO_H
#define RECOMP_SEASON_CRO_PO_H

#include <stdint.h>

/* After each set_up_rules of a Croatian league (season_sizes_cro_rules, the last rules step): the places, the stage
 * count and the notes of a season with the play-offs. */
void season_cro_po_rules(uint32_t obj);

/* CroA2a::advance_stage 0x516060 and the result handler 0x7ebc40: 1 when the North plays the play-offs this season. */
int season_cro_po_advance(uint32_t obj);
int season_cro_po_result(uint32_t obj, int stage);

/* For season_playoffs_hold: 2 entry e waits for the play-offs, 1 they are settled, 0 none. */
int season_cro_po_unfinished(int e, int year, const char **file);

/* Pure (season_cro_po_plan.c): the play-offs of a season whose Druga HNL rows have this playoffs text: 0 none, 1 the
 * 2001/02 form (the North's winner v the Prva HNL's 11th, the South's v its 12th), 2 the form of 2002/03 to 2005/06 (the
 * winners meet, the loser meets the Prva HNL's 11th). */
int season_cro_po_form(int season, const char *playoffs_text);

/* The host of the first leg: of the winners' tie (1 the South), and of the tie with the 11th (1 the Prva HNL club). */
int season_cro_po_south_first(int season);
int season_cro_po_upper_first(int season);

/* The form:<text> of the format-row check, or NULL. */
const char *season_cro_po_text(int season, int form);

#endif
