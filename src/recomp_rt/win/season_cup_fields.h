/* The real fields of the engine's cups (0.7.4, L33; season_cup_engine.c, "The field"). The tables:
 * tools/seasons/make_cup_fields.py. These functions read no game memory, so a host test runs them. */
#ifndef RECOMP_SEASON_CUP_FIELDS_H
#define RECOMP_SEASON_CUP_FIELDS_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char *nation;      /* the nation part of the class file: den */
    const char *name;        /* the long name of a club in a database (code page 1252) */
} SeasonCupFieldClub;

typedef struct {
    const char *file;
    int season;
    int count;
    const int16_t *clubs;    /* numbers of season_cup_field_clubs, ascending */
} SeasonCupFieldNames;

typedef struct {
    const char *file;
    int season;              /* the first season of the row */
    const char *full;        /* the divisions whose clubs all enter, the strongest first (names in the data, ";") */
    const char *near;        /* the divisions that fill the missing places first, or NULL */
} SeasonCupField;

extern const SeasonCupFieldClub season_cup_field_clubs[];       /* by nation and name */
extern const int season_cup_field_club_count;
extern const SeasonCupFieldNames season_cup_field_names[];      /* by file and season */
extern const int season_cup_field_names_count;
extern const SeasonCupField season_cup_fields[];                /* by file and season */
extern const int season_cup_field_count;

/* The latest row of the cup that is not later than the season, or NULL. */
const SeasonCupField *season_cup_field(const char *file, int season);
/* The named clubs of the cup's edition: the latest edition of the table that is not later than the season, or NULL. */
const SeasonCupFieldNames *season_cup_field_named(const char *file, int season);
/* 1 when the edition names a club of this long name. */
int season_cup_field_names_club(const SeasonCupFieldNames *names, const char *name);
/* The place of a division in a list of full or near (0 the first), or -1. */
int season_cup_field_division(const char *list, const char *division);

#endif
