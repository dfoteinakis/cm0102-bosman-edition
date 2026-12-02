/* The group formats of the Asian and South American club cups (0.7.4 slice 27, season_club_groups.h): every row
 * makes a format whose dates lie in order and inside the window of its entry. */
#include "season_club_groups.h"
#include "season_club_editions.h"

#include <stdio.h>
#include <string.h>

static int fails;

#define CHECK(c, ...)                                                                                                  \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            fails++;                                                                                                   \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                                                               \
            printf(__VA_ARGS__);                                                                                       \
            printf("\n");                                                                                              \
        }                                                                                                              \
    } while (0)

/* Days from 1 January of y to a date of month 0 to 11 and years after y. */
static int day_of(const int8_t *d, int y)
{
    int n = 0;
    for (int k = 0; k < d[2]; k++) n += 365 + season_club_is_leap(y + k);
    return n + season_club_day_of_year(d[0], d[1] + 1, y + d[2]);
}

/* The next start of the cup's entry after the edition of year y begins (season_club_cups.c, section 2 of the club
 * cups research): Asia 28 August of y + 1, South America 10 January of y + 1. */
static int window_end(const char *file, int y)
{
    int8_t asia[3] = {28, 7, 1}, south[3] = {10, 0, 1};
    return day_of(!strcmp(file, "new_sudamericana") ? south : asia, y);
}

static void check(const char *file, int y, int want_groups)
{
    SeasonCupGroups g;
    int ok = season_club_groups_make(file, y, &g);
    CHECK(ok == (want_groups > 0), "%s %d: format %d, want groups %d", file, y, ok, want_groups);
    if (!ok) return;
    CHECK(g.groups == want_groups, "%s %d: %d groups, want %d", file, y, g.groups, want_groups);
    int days = 0;
    while (days < 10 && g.days[days][0]) days++;
    int last = -1;
    for (int d = 0; d < days; d++) {
        int at = day_of(g.days[d], y);
        CHECK(at > last, "%s %d: match day %d not after the one before", file, y, d);
        last = at;
    }
    int draw = day_of(g.draw, y);
    CHECK(draw < day_of(g.days[0], y), "%s %d: group draw %d not before the first match day", file, y, draw);
    int rounds = 0;
    while (rounds < 5 && g.ko[rounds].legs) rounds++;
    CHECK((1 << rounds) == g.ko_clubs, "%s %d: %d knockout rounds for %d clubs", file, y, rounds, g.ko_clubs);
    int prev = last;
    for (int i = rounds - 1; i >= 0; i--) {
        int at = day_of(&g.ko[i].day, y);
        CHECK(at > prev, "%s %d: knockout round %d (%d) not after %d", file, y, rounds - 1 - i, at, prev);
        prev = at + (g.ko[i].legs == 2 ? g.ko[i].gap : 0);
    }
    CHECK(prev < window_end(file, y), "%s %d: the final (%d) after the entry's next start (%d)", file, y, prev,
          window_end(file, y));
    const SeasonClubGroupRow *r = season_club_group_row(file, y);
    int bdoy, byear;
    if (r && season_club_groups_base_day(r, y, &bdoy, &byear)) {
        int8_t b[3] = {0, 0, (int8_t)(byear - y)};
        int at = (byear > y ? 365 + season_club_is_leap(y) : 0) + bdoy;
        (void)b;
        CHECK(at + (r->base_legs == 2 ? 7 : 0) < draw, "%s %d: first stage (%d) not before the group draw (%d)", file,
              y, at, draw);
    }
}

int main(void)
{
    static const int acl[] = {4, 7, 7, 6, 7, 7, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 10, 10, 0, 10, 3, 3, 4, 4};
    CHECK(!season_club_groups_make("asia_club_champ", 2001, &(SeasonCupGroups){0}), "ACL 2001 keeps the zones");
    for (int y = 2002; y <= 2027; y++) check("asia_club_champ", y, acl[y - 2002]);
    for (int y = 2024; y <= 2027; y++) check("new_acl_two", y, 8);
    for (int y = 2002; y <= 2020; y++) check("new_sudamericana", y, 0);
    for (int y = 2021; y <= 2027; y++) check("new_sudamericana", y, 8);
    CHECK(season_club_groups_file("new_acl_two") && !season_club_groups_file("sco_lge_cup"), "files");
    /* The ACL of 2004 to 2008: the holder goes straight to the quarter-finals (7 groups of the other 28). */
    SeasonCupGroups g;
    CHECK(season_club_groups_make("asia_club_champ", 2003, &g) && g.byes && g.bye_kind == CLUB_GROUPS_BYE_HOLDER,
          "ACL 2004 holder bye");
    CHECK(season_club_groups_make("new_sudamericana", 2021, &g) && g.base_rounds == 1 &&
              g.extra_kind == CLUB_GROUPS_EXTRA_LIB_THIRD && g.per_group == 1,
          "Sudamericana 2021: first stage, group winners and the Libertadores third places");
    /* Every group of every row holds 4 clubs, or as the rows say: the Sudamericana from 2021 has 32 group clubs (16
     * first-stage winners, 12 of Argentina and Brazil, 4 Libertadores places), the ACL of 2004 to 2008 the holder
     * outside its groups, the ACL Elite 8 clubs a group. */
    for (int y = 2002; y <= 2027; y++) {
        static const char *files[3] = {"asia_club_champ", "new_acl_two", "new_sudamericana"};
        for (int f = 0; f < 3; f++) {
            const SeasonClubGroupRow *r = season_club_group_row(files[f], y);
            if (!r || r->groups <= 0) continue;
            int direct = r->clubs - r->base_clubs + r->base_clubs / 2 - (r->bye_kind == CLUB_GROUPS_BYE_HOLDER);
            int sizes[16];
            CHECK(season_cup_group_sizes(direct, r->groups, sizes), "%s %d: no group sizes", files[f], y);
            int want = y >= 2024 && f == 0 ? 8 : 4;
            CHECK(sizes[0] == want && sizes[r->groups - 1] == want, "%s %d: groups of %d to %d, want %d",
                  files[f], y, sizes[r->groups - 1], sizes[0], want);
        }
    }
    /* Through the lookup of the cup engine (season_cup_groups, season_cups_more.c). */
    const SeasonCupGroups *a = season_cup_groups("new_acl_two", 2025), *b = season_cup_groups("new_acl_two", 2025);
    CHECK(a && a == b && a->groups == 8, "season_cup_groups gives the club cups' format, cached");
    CHECK(!season_cup_groups("new_sudamericana", 2019), "Sudamericana 2019 is a knockout");
    /* The Copa Sudamericana's knockout editions (season_club_sud_plan): every club enters once, each round holds the
     * winners of the round before and its new clubs, the last round is the final. */
    struct { int year, n, rounds, first_round; } plans[] = {
        {2003, 35, 6, SUD_SECTION}, {2005, 34, 6, SUD_SECTION}, {2007, 34, 6, SUD_SECTION},
        {2017, 44 + SUD_LIB_CLUBS, 6, 44}, {2020, 44 + SUD_LIB_CLUBS, 6, 44}, {2008, 34, 0, 0}, {2016, 47, 0, 0}};
    for (size_t i = 0; i < sizeof plans / sizeof plans[0]; i++) {
        SeasonClubEdition e = {0};
        e.first = 30, e.last = 340, e.year = e.last_year = plans[i].year, e.legs = e.final_legs = 2;
        e.clubs = plans[i].n;
        SeasonClubRound r[8];
        int count = season_club_sud_plan(&e, plans[i].n, r);
        CHECK(count == plans[i].rounds, "Sudamericana %d: %d rounds, want %d", plans[i].year, count, plans[i].rounds);
        if (!count) continue;
        CHECK(r[0].teams == plans[i].first_round, "Sudamericana %d: first round %d", plans[i].year, r[0].teams);
        int fresh = 0, alive = 0, next_slot = 0;
        for (int k = 0; k < count; k++) {
            CHECK(r[k].first == next_slot || !r[k].fresh, "Sudamericana %d round %d: first slot %d, want %d",
                  plans[i].year, k, r[k].first, next_slot);
            next_slot += r[k].fresh;
            fresh += r[k].fresh;
            CHECK(r[k].teams == alive + r[k].fresh && r[k].ties * 2 == r[k].teams,
                  "Sudamericana %d round %d: %d teams from %d winners and %d new", plans[i].year, k, r[k].teams,
                  alive, r[k].fresh);
            alive = r[k].ties;
            CHECK(k == 0 || r[k].match > r[k - 1].match, "Sudamericana %d round %d: day not after", plans[i].year, k);
        }
        CHECK(fresh == plans[i].n && r[count - 1].teams == 2, "Sudamericana %d: %d clubs enter, final of %d",
              plans[i].year, fresh, r[count - 1].teams);
        CHECK(season_club_sud_lib_clubs(plans[i].year) == (plans[i].first_round == 44 ? SUD_LIB_CLUBS : 0),
              "Sudamericana %d: Libertadores clubs", plans[i].year);
    }
    printf("%s\n", fails ? "FAILED" : "ok");
    return fails != 0;
}
