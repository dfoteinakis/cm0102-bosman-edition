/* The fields of the engine's cups (season_cup_fields.c): the look-ups and the order of the tables. */
#include "season_cup_fields.h"

#include <stdio.h>
#include <string.h>

static int failed;
#define CHECK(x, what)                                                                                                 \
    do {                                                                                                               \
        if (!(x)) failed++, printf("FAIL %s\n", what);                                                                 \
    } while (0)

int main(void)
{
    CHECK(!season_cup_field("den_cup", 2005) && !season_cup_field("nir_cup", 2010), "a cup or season with no field");
    const SeasonCupField *f = season_cup_field("den_cup", 2300);
    CHECK(f && f->season == 2006 && season_cup_field_division(f->full, "Danish Premier Division") == 0 &&
              season_cup_field_division(f->full, "Danish Second Division") == 2 &&
              season_cup_field_division(f->full, "Danish") == -1 && season_cup_field_division(f->full, NULL) == -1 &&
              season_cup_field_division(NULL, "Danish Premier Division") == -1,
          "the divisions of the Danish Cup");
    f = season_cup_field("gre_cup", 2020);
    CHECK(f && season_cup_field_division(f->full, "Greek National B Division") < 0, "Greek Cup 2020/21: one division");
    f = season_cup_field("gre_cup", 2021);
    CHECK(f && season_cup_field_division(f->full, "Greek National B Division") == 1, "Greek Cup 2021/22: two divisions");
    const SeasonCupFieldNames *n = season_cup_field_named("den_cup", 2016), *l = season_cup_field_named("den_cup", 2300);
    CHECK(n && n->season == 2016 && l && l->season == 2025, "the edition of a season and of one after the last page");
    CHECK(season_cup_field_names_club(n, "Aarhus Fremad") == 1, "a club that the page names");
    CHECK(!season_cup_field_names_club(n, "No Such Club") && !season_cup_field_names_club(n, NULL) &&
              !season_cup_field_names_club(NULL, "Aarhus Fremad"),
          "a club that no page names");
    for (int i = 0; i < season_cup_field_names_count; i++) {
        const SeasonCupFieldNames *e = &season_cup_field_names[i];
        for (int k = 0; k < e->count; k++)
            if (!season_cup_field_names_club(e, season_cup_field_clubs[e->clubs[k]].name)) failed++;
        CHECK(season_cup_field(e->file, e->season) != NULL, "an edition with no field row");
    }
    printf("%d failed\n", failed);
    return failed != 0;
}
