/* The regions and ties of the Japanese transition season of 2026 (0.7.4 slice 22, season_jap_vision_plan.c). */
#include "season_jap_vision_plan.h"
#include "season_subgroups.h"

#include <stdio.h>
#include <string.h>

static int fails;
#define CHECK(cond, ...) do { if (!(cond)) { fails++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); \
                                             printf("\n"); } } while (0)

/* "J1 100 Year Vision League" (Wikipedia, read 2 December 2026): East, then West. */
static const char *const J1[20] = {
    "Kashima Antlers", "Mito Hollyhock", "Urawa Red Diamonds", "JEF United Chiba", "Kashiwa Reysol", "FC Tokyo",
    "Tokyo Verdy 1969", "Machida Zelvia", "Kawasaki Frontale", "Yokohama F Marinos", "Shimizu S-Pulse",
    "Nagoya Grampus", "Kyoto Purple Sanga", "Gamba Osaka", "Cerezo Osaka", "Vissel Kobe", "Fagiano Okayama",
    "Sanfrecce Hiroshima", "Avispa Fukuoka", "V-Varen Nagasaki"};

int main(void)
{
    const char *name[20];
    unsigned id[20];
    int region[20], east = 0;
    for (int i = 0; i < 20; i++) {
        name[i] = J1[(i * 7) % 20];
        id[i] = (unsigned)i;
    }
    CHECK(jap_vision_regions(20, name, id, region), "20 clubs");
    for (int i = 0; i < 20; i++) CHECK(region[i] == ((i * 7) % 20 < 10 ? JAP_EAST : JAP_WEST), "%s", name[i]);
    CHECK(!jap_vision_regions(19, name, id, region), "an odd count has no regions");
    name[0] = "Unknown Club";
    CHECK(jap_vision_place("Unknown Club") == -1 && jap_vision_regions(20, name, id, region), "a club of no town");
    for (int i = 0; i < 20; i++) east += region[i] == JAP_EAST;
    CHECK(east == 10 && region[0] == JAP_WEST, "two regions of ten");

    static SubgroupsPlan p;
    CHECK(season_subgroups_plan1(20, region, 2, &p) == 18, "18 rounds");
    for (int i = 0; i < 20; i++) CHECK(season_subgroups_matches(&p, i) == 18, "club %d plays 18", i);
    for (int r = 0; r < p.rounds; r++) {
        CHECK(p.count[r] == 10, "round %d has 10 matches", r);
        for (int k = 0; k < p.count[r]; k++) CHECK(region[p.home[r][k]] == region[p.away[r][k]], "a match across regions");
    }

    int t[2];
    CHECK(jap_vision_stage(10, 0) == 9 && jap_vision_rank(10, 9) == 0 && jap_vision_rank(10, 0) == 9, "the final is last");
    jap_vision_tie(10, 0, 2, t);
    CHECK(t[0] == 10 && t[1] == 0, "two legs: the West first at home, the East has the second leg");
    jap_vision_tie(10, 3, 1, t);
    CHECK(t[0] == 3 && t[1] == 13, "one match at the East club");
    if (fails) return 1;
    printf("season_jap_vision: PASS\n");
    return 0;
}
