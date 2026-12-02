/* The real fields of the engine's cups: the look-ups (season_cup_fields.h). */
#include "season_cup_fields.h"

#include <string.h>

const SeasonCupField *season_cup_field(const char *file, int season)
{
    const SeasonCupField *best = NULL;
    for (int i = 0; file && i < season_cup_field_count; i++)
        if (!strcmp(season_cup_fields[i].file, file) && season_cup_fields[i].season <= season) best = &season_cup_fields[i];
    return best;
}

const SeasonCupFieldNames *season_cup_field_named(const char *file, int season)
{
    const SeasonCupFieldNames *best = NULL;
    for (int i = 0; file && i < season_cup_field_names_count; i++)
        if (!strcmp(season_cup_field_names[i].file, file) && season_cup_field_names[i].season <= season)
            best = &season_cup_field_names[i];
    return best;
}

static int club_number(const char *file, const char *name)
{
    int lo = 0, hi = season_cup_field_club_count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        const SeasonCupFieldClub *c = &season_cup_field_clubs[mid];
        int d = strncmp(c->nation, file, 3);
        if (!d) d = strcmp(c->name, name);
        if (!d) return mid;
        if (d < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int season_cup_field_names_club(const SeasonCupFieldNames *names, const char *name)
{
    int x = names && name ? club_number(names->file, name) : -1;
    if (x < 0) return 0;
    int lo = 0, hi = names->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (names->clubs[mid] == x) return 1;
        if (names->clubs[mid] < x) lo = mid + 1;
        else hi = mid - 1;
    }
    return 0;
}

int season_cup_field_division(const char *list, const char *division)
{
    size_t len = division ? strlen(division) : 0;
    int at = 0;
    for (const char *p = list; p && len; at++) {
        const char *end = strchr(p, ';');
        if ((end ? (size_t)(end - p) : strlen(p)) == len && !strncmp(p, division, len)) return at;
        p = end ? end + 1 : NULL;
    }
    return -1;
}
