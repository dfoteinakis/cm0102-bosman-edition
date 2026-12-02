/* The European play-off shape (0.7.4 slice 3; shape key europe:N, docs/research/2026-12-01-format-shapes.md): a
 * play-off of clubs of a league table whose winner takes a continental place in place of a promotion. The plan is pure C
 * (season_europe_po_plan.c, ctest season_europe_po); the game part is season_europe_po.c.
 *
 * A nation calls the shape with one line in its own file:
 *
 *     static int my_form(int season, SeasonEuropeForm *f) { ... return 1 when the season has the play-off; }
 *     SEASON_EUROPE_PO("hol_prm", my_form)
 *
 * season is the start year of the rules row that the league's edition plays (season_sizes_row_season). The league must
 * be a plain league: advance_stage (vtable +0x28) the empty 0x5a8f60 and the result handler (+0x44) the base 0x686940,
 * with no stages of its own and no other kind that gives it stages in that season (season_playoffs.c, the Belgian
 * stages). The shape then:
 *   - in the rules step of each edition (season_sizes_rules): the stage count +0x2c (one stage per bracket) and the
 *     shape note europe:N (N the clubs of all brackets);
 *   - on the day the table is complete (advance_stage): the entrants and one Cup_Stage per bracket;
 *   - at the final places (record_final_positions 0x68aa30, before the European places): the winner of each bracket
 *     takes the final place of the bracket's best placed entrant and that club the winner's, so Uefa_Seeding gives the
 *     winner the place that the table gave the best placed entrant. The table keeps its order;
 *   - the season change of the league's entry waits for the brackets (season_playoffs_hold). */
#ifndef RECOMP_SEASON_EUROPE_PO_H
#define RECOMP_SEASON_EUROPE_PO_H

#include <stdint.h>

#define SEASON_EUROPE_PO_MAX_BRACKETS 3
#define SEASON_EUROPE_PO_MAX_CLUBS 4    /* the clubs of a bracket: 2 (a final) or 4 (semi-finals and a final) */
#define SEASON_EUROPE_PO_MAX_ROWS 64

typedef struct {
    int clubs;                  /* 2 or 4 */
    int legs;                   /* the legs of each semi-final: 1 or 2 (a bracket of 2 has none) */
    int final_legs;             /* 1 or 2 */
} SeasonEuropeBracket;

typedef struct {
    int brackets;               /* 1 to SEASON_EUROPE_PO_MAX_BRACKETS; the brackets take the table's clubs in turn */
    SeasonEuropeBracket b[SEASON_EUROPE_PO_MAX_BRACKETS];
    /* The table place (from 1) of the first entrant of bracket 0. 0: the place after the nation's direct league places
     * of the coming access list (season_uefa_league_places), so the play-off decides the nation's last league place. */
    int first;
    int skip_cup_winner;        /* the domestic cup winner (it has its own place) never plays: the next club plays */
} SeasonEuropeForm;

typedef int (*SeasonEuropeFormFn)(int season, SeasonEuropeForm *out);

/* Adds a nation's form for a league file (at most 16). Called before main by SEASON_EUROPE_PO. */
void season_europe_po_register(const char *file, SeasonEuropeFormFn fn);
#define SEASON_EUROPE_PO(file, fn) \
    __attribute__((constructor)) static void season_europe_po_register_##fn(void) { season_europe_po_register(file, fn); }

/* ---- The plan (pure, season_europe_po_plan.c) ---- */

/* 1 when the form is one that the shape plays (bracket count, clubs and legs in range). */
int season_europe_po_valid(const SeasonEuropeForm *f);
/* The clubs of all brackets. */
int season_europe_po_clubs(const SeasonEuropeForm *f);
/* The row index (from 0) of the first entrant: the form's first place, or with first 0 the row after `direct` league
 * places (direct < 0: none known, no play-off). The cup winner's row (cup_row, -1 for none) takes no league place, so a
 * cup winner above that row moves it one down. -1 when there is no such row. */
int season_europe_po_first_row(const SeasonEuropeForm *f, int direct, int cup_row, int rows);
/* The entrants of each bracket as row indexes in table order, from row `first` on, the cup winner's row left out when
 * the form says so. out[b][k] is the k-th best placed club of bracket b. Returns 1 when every bracket fills. */
int season_europe_po_pick(const SeasonEuropeForm *f, int first, int cup_row, int rows,
                          int out[SEASON_EUROPE_PO_MAX_BRACKETS][SEASON_EUROPE_PO_MAX_CLUBS]);
/* The list order of a bracket's Cup_Stage, as indexes into its entrants (best placed first). With fixed pairs the
 * stage pairs list 0 v 1 and 2 v 3, and list 0 is at home in the first match (Cup_Stage::map_fixture_tree 0x5241e0):
 * two legs give the better placed club the second leg at home (4th, 1st, 3rd, 2nd), one match gives it the match at
 * home (1st, 4th, 2nd, 3rd). */
void season_europe_po_order(int clubs, int legs, int order[SEASON_EUROPE_PO_MAX_CLUBS]);

/* ---- The game (season_europe_po.c) ---- */

/* After season_playoffs_rules in season_sizes_rules: the stage count and the shape note of the edition, or no stages. */
void season_europe_po_rules(uint32_t obj);
/* The wrap of 0x5a8f60 (season_uefa_cup.c): 1 when obj is a league of the shape (the wrap then returns). */
int season_europe_po_advance(uint32_t obj);
/* The wrap of 0x686940 (season_playoffs.c): 1 when the result is one of a bracket (no news of promotion or relegation). */
int season_europe_po_result(uint32_t obj, int stage, uint32_t club, int code);
/* The wrap of 0x68aa30 (season_bel_playoffs.c), after the original: the winners take their places. */
void season_europe_po_final_places(uint32_t obj);
/* season_playoffs_hold: 0 when entry e holds no league of the shape that waits, 1 when all are complete, 2 when one is
 * not (*file gets its file). */
int season_europe_po_unfinished(int e, int year, const char **file);
/* 1 when obj is a league of the shape this edition (season_playoffs.c leaves it out of the net). */
int season_europe_po_holds(uint32_t obj);

#endif
