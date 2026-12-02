/* The qualifying of the CONCACAF Gold Cup and of the OFC Nations Cup (0.7.4 slice 28c, items C33 and C35, issue 193):
 * national teams in the steps of a chain (season_club_chain.h). Research: docs/research/2026-12-02-concacaf-ofc.md. */
#ifndef RECOMP_SEASON_NAT_QUAL_H
#define RECOMP_SEASON_NAT_QUAL_H

#include <stdint.h>

#include "season_club_chain.h"

#define NATQ_GOLD "new_goldcup_qual"
#define NATQ_OFC "new_ofc_qual"
#define NATQ_MAX 18                     /* nations of one edition, play-in and prelims */

/* ---- Pure part (season_nat_qual_rules.c) ---- */

typedef struct {
    const char *file;
    int start;                          /* the object's year (+0x40): the year of the first match */
    int finals;                         /* the year of the finals */
    const char *teams;                  /* the real entrants in the order of the chain's list, names of nation.dat */
    const char *out;                    /* members that did not enter (and do not go straight to the finals) */
    const char *host;                   /* the host of a qualifying at one place, "" at home and away */
    int through;                        /* a last phase of groups: the places of each group that qualify */
} NatQualEdition;

extern const NatQualEdition season_nat_qual_editions[];
extern const int season_nat_qual_edition_count;

/* The edition of the finals of a year, after the table the last row. gold 1 the Gold Cup, 0 the OFC Nations Cup. NULL
 * when those finals have no qualifying. */
const NatQualEdition *season_nat_qual_edition(int gold, int finals);
/* The object's year of the qualifying of those finals, 0 with none. */
int season_nat_qual_start(int gold, int finals);
/* The finals year of the first qualifying whose object's year is after `start`, 0 with none within 12 years. held(y):
 * the finals are held in year y. */
int season_nat_qual_next(int gold, int start, int (*held)(int));
/* Name i of a ";" list into out: 1, or 0 at the end of the list. */
int season_nat_qual_name(const char *list, int i, char *out, int room);

/* The quarter-finals of a Gold Cup of three groups: 8 places in pair order, place and group ("1A" the winner of A, "3B"
 * the third of B). thirds: the groups of the two best thirds, in any order. Returns 1. */
int season_gold_bracket12(int year, const char thirds[2], char out[8][3]);
/* The draw of n teams in order of rank into g groups: at[i] is the group of team i. The first g go to the groups in
 * order, each further pot by chance. Returns 1. */
int season_gold_pots(int n, int g, ChainRandom rnd, void *ctx, int *at);

/* ---- Game part (season_nat_qual.c) ---- */

int season_nat_qual_is(uint32_t obj);
int season_nat_qual_record(uint32_t rec);
/* The chain's list of national teams (season_club_chain_game.c collect); a place with no team is 0. */
int season_nat_qual_list(uint32_t obj, const SeasonChain *c, int phase, uint32_t *out);
int season_nat_qual_through(uint32_t obj);
/* The teams that qualified for the finals of a year, in the order of the ties or groups (0: an empty place): the count, 0
 * when this game does not play the qualifying or it is not over. */
int season_nat_qual_winners(int gold, int finals, uint32_t *out, int max);
/* The teams that went straight to the Gold Cup of a year by the Nations League, as the object kept them, and the same from
 * the Nations League now (season_gold_cup.c). The count. */
int season_nat_qual_direct(int finals, uint32_t *out, int max);
int season_gold_cup_direct(int finals, uint32_t *out, int max);
/* The losers of its last ties, in the order of the ties. */
int season_nat_qual_losers(int gold, int finals, uint32_t *out, int max);
/* The last match day of the qualifying of those finals (days since 1970), 0 when this game does not play it. */
long season_nat_qual_last_day(int gold, int finals);
/* 1 when the nation entered that qualifying or left it, so that it does not go straight to the finals. */
int season_nat_qual_enters(int gold, int finals, uint32_t nation);
/* The form of the played qualifying for the format-row check, with ">" after it, or "". */
void season_nat_qual_form(int gold, int finals, char *out, int room);
/* 1, and the two teams of the base cup, when the Eur_Super_Cup constructor runs for an object of this file. */
int season_nat_qual_base(uint32_t obj, uint32_t two[2]);

#endif
