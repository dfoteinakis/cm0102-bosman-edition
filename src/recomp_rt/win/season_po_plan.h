/* The plans of the play-off group and the stage final (0.7.4 slice 4; spec docs/specs/2026-12-01-release-0.7.4-spec.md,
 * the shapes group:N, final:N and title:N of docs/research/2026-12-01-format-shapes.md). Pure functions: no game
 * memory, so tests/seasons/test_season_po_plan.c runs them alone. The runtime is season_po_shapes.c. */
#ifndef RECOMP_SEASON_PO_PLAN_H
#define RECOMP_SEASON_PO_PLAN_H

#define SEASON_PO_GROUP_MAX 8           /* the most clubs of a play-off group */

/* 1 when a playoffs text of the rules table names a promotion play-off group ("3rd-6th: promotion play-off group (one
 * place)"): the promotion play-off places play a mini-league after the season, not a ladder. The encoder reads the
 * same words (tools/seasons/encode_leagues.py GROUP_PLAYOFF), so the format table gives group:N for that row. */
int season_po_group_text(const char *playoffs_text);

/* The divisor of the start points of a play-off group of a file and season (the row's start year), or 0 for none.
 * Each club of the group starts with (its league points - the points of the lowest club of the group) / divisor,
 * rounded down. */
int season_po_group_divisor(const char *file, int season);

/* The start points of the clubs of a group from their league points: start[i] as season_po_group_divisor says. */
void season_po_group_start(const int *points, int n, int divisor, int *start);

/* The rounds of a group of n clubs that meet `meetings` times: meetings x (n - 1), n rounded up to even. */
int season_po_group_rounds(int n, int meetings);

/* The championship of two stage winners and the best clubs of the aggregate table (the K League 2004 to 2006):
 * order holds the clubs of the aggregate table, best first (n of them); w1 and w2 are the winners of the first and the
 * second stage. A club that wins both stages takes the first stage's place, and the best club of the aggregate table
 * that is not in takes the second's. The other two places go to the best two clubs of the aggregate table that are
 * not stage winners. The stage winner with the better aggregate place plays the lower of those two; the other stage
 * winner plays the higher. out gets the tree order of the knockout: {first stage winner, its opponent, second stage
 * winner, its opponent}; each stage winner is at home in the semi-final, and the winner of the first semi-final at
 * home in the first leg of the final. Returns 4, or 0 when the table has too few clubs. */
int season_po_stage_four(const int *order, int n, int w1, int w2, int out[4]);

#endif
