/* The regions and the final ties of the Japanese transition season of 2026 (0.7.4 slice 22, item S05;
 * season_jap_vision.c).
 *
 * This file is pure (no game memory): the unit test tests/seasons/test_season_jap_vision.c runs it. */
#ifndef RECOMP_SEASON_JAP_VISION_PLAN_H
#define RECOMP_SEASON_JAP_VISION_PLAN_H

#define JAP_VISION_CLUBS 24
#define JAP_EAST 0
#define JAP_WEST 1

/* The place of a club's town from the north-east to the south-west of Japan by a part of its name, or -1. */
int jap_vision_place(const char *name);

/* The region of each of n clubs (n even): the n / 2 clubs whose towns come first are the East, the others the West. A
 * club whose town is not known comes after the others; level clubs by id. Returns 0 on a bad count. */
int jap_vision_regions(int n, const char *const *name, const unsigned *id, int *region);

/* The stage of the tie of rank r (0 the first places) among `ties`: the final is the last. */
int jap_vision_stage(int ties, int rank);
int jap_vision_rank(int ties, int stage);

/* The clubs of the tie of rank r in a table order with the East before the West: list[0] plays the first match (or the
 * only one) at home, list[1] the second leg. Two legs: the West has the first, the East the second (the J1 page). One
 * match: the East is at home (J2 and J3: the A group's club; with two groups here the East). */
void jap_vision_tie(int ties, int rank, int legs, int list[2]);

#endif
