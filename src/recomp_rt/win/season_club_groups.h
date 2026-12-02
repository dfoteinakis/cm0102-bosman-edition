/* Group stages of the Asian and South American club cups (0.7.4 slice 27, items C24, C25 and C27, issue 193).
 * Research and decisions: docs/research/2026-12-02-afc-conmebol-cups.md.
 *
 * The AFC Champions League (class AsiaClubChamp, file asia_club_champ), the AFC Champions League Two (new_acl_two) and
 * the Copa Sudamericana (new_sudamericana; both World_Club_Cup objects of season_club_cups.c) are Cup classes. In a
 * season with a group stage they play on the cup group engine of 0.6.0 (season_cup_groups.c): an optional first
 * stage (the cup's own round table), groups, then a knockout. This file holds the part that does not touch the
 * game's memory: the formats by season and the dates. season_cups_more.c asks it for the group format of these
 * files (season_cup_groups), and the game part of each cup builds its first stage from it. */
#ifndef RECOMP_SEASON_CLUB_GROUPS_H
#define RECOMP_SEASON_CLUB_GROUPS_H

#include <stdint.h>

#include "season_cups.h"

/* The byes of a format (SeasonCupGroups.bye_kind): the clubs of the cup that skip the groups. */
#define CLUB_GROUPS_BYE_EUROPE 0        /* the clubs with a European mark (slice 21c, the Scottish League Cup) */
#define CLUB_GROUPS_BYE_HOLDER 1        /* the last winner of the cup's record (the ACL of 2004 to 2008) */

/* The clubs that join the knockout from another competition (SeasonCupGroups.extra_kind). */
#define CLUB_GROUPS_EXTRA_NONE 0
#define CLUB_GROUPS_EXTRA_LIB_THIRD 1   /* the third places of the Copa Libertadores groups (the Sudamericana) */

typedef struct {
    const char *file;        /* asia_club_champ, new_acl_two, new_sudamericana */
    int from;                /* the object's year (+0x40) from which the row holds; the latest row not later holds */
    int groups;              /* 0: no group stage from this year (the cup's knockout) */
    int clubs;               /* the clubs of the cup: the first stage's and those that go straight to the groups */
    int base_clubs;          /* the clubs of a first-stage knockout before the groups, 0 for none */
    int8_t base_legs;        /* 1 or 2 */
    int8_t base_pairs;       /* 1: each first-stage tie is of two clubs of one nation */
    int8_t base_first[3];    /* the first match of the first stage: day, month (1 to 12), years after +0x40 */
    int8_t meetings;         /* 1 single, 2 double round robin */
    int8_t per_group;        /* the clubs of each group that go through */
    int8_t bye_kind;         /* CLUB_GROUPS_BYE_* (only with byes) */
    int8_t extra_kind;       /* CLUB_GROUPS_EXTRA_* */
    int ko_clubs;            /* the clubs of the knockout: 4, 8 or 16 */
    const char *ko_legs;     /* one character a round, from the first knockout round to the final: '1' or '2' */
    int8_t group_first[3];   /* the first group match day: day, month (1 to 12), years after +0x40 */
    int8_t step;             /* the days from one group match day to the next */
    int8_t final[3];         /* the final (its first leg): day, month (1 to 12), years after +0x40 */
    const char *source;      /* the rules row's dates that the row follows (comment only) */
} SeasonClubGroupRow;

/* The row of file for an object of year y (+0x40), or NULL. A row with groups 0 also counts (it ends a format). */
const SeasonClubGroupRow *season_club_group_row(const char *file, int y);

/* 1 when file is one of the files of this table. */
int season_club_groups_file(const char *file);

/* The group format of file for an object of year y, filled into *out, or 0 (no group stage that year). The match
 * days move off the FIFA days (season_club_meets_duty), the knockout rounds lie evenly from 14 days after the last
 * group match day to the final. out->days and the dates of out->ko are by month 0 to 11 and years after y, as
 * SeasonCupGroups holds them. */
int season_club_groups_make(const char *file, int y, SeasonCupGroups *out);

/* The day of the first-stage round of a row in an object of year y: the day of the year (from 0) and its calendar
 * year. Returns 0 when the row has no first stage. */
int season_club_groups_base_day(const SeasonClubGroupRow *r, int y, int *doy, int *year);

/* The game part (season_club_cups.c): the clubs that join the knockout of a cup with extra_kind (out, at most max),
 * in order. Returns the count, 0 when none are known (the knockout then takes the best clubs of the next place). */
int season_club_groups_extra(uint32_t cup, int kind, uint32_t *out, int max);

/* The game part (season_club_cups.c): the clubs that lost in the last qualifying stage of the Copa Libertadores of
 * year y (item C26), at most max into out; the count. */
int season_liber_qual_losers(int y, uint32_t *out, int max);

/* The game part (season_cup_groups.c): 1 when the club is a bye of the cup in a format of bye_kind. */
int season_club_groups_is_holder(uint32_t cup, uint32_t club);
uint32_t season_club_groups_holder(uint32_t cup);   /* the holder of the cup's record, or 0 */

#endif
