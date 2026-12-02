/* The regions and the final ties of the Japanese transition season of 2026 (season_jap_vision_plan.h).
 *
 * The regions: "J1 100 Year Vision League" (Wikipedia, read 2 December 2026): East the ten clubs of the capital area,
 * Kashima, Mito, Urawa, Chiba, Kashiwa, FC Tokyo, Verdy, Machida, Kawasaki and Yokohama F. Marinos; West the ten others.
 * "2026 J2-J3 100 Year Vision League": two groups in the East and two in the West with the J3 clubs. The game has no J3
 * (L5): its J2 clubs play in an East and a West of ten. The towns stand from the north-east to the south-west, so a J1
 * of the real clubs gives the real regions and any other set of clubs two regions by the map. */
#include "season_jap_vision_plan.h"

#include <stddef.h>
#include <string.h>

static const char *const TOWNS[] = {
    "sapporo", "hachinohe", "akita", "yamagata", "sendai", "fukushima", "iwaki", "mito", "kashima", "tochigi", "gunma",
    "kusatsu", "omiya", "urawa", "jef", "chiba", "kashiwa", "tokyo", "verdy", "machida", "kawasaki", "yokohama", "shonan",
    "bellmare", "sagamihara", "kofu", "nagano", "matsumoto", "fujieda", "iwata", "gifu",
    "shimizu", "nagoya", "niigata", "toyama", "kanazawa", "kyoto", "shiga", "gamba", "cerezo", "osaka", "nara", "kobe",
    "okayama", "tottori", "hiroshima", "yamaguchi", "tokushima", "sanuki", "imabari", "ehime", "kochi", "fukuoka",
    "kitakyushu", "tosu", "oita", "kumamoto", "nagasaki", "miyazaki", "kagoshima", "ryukyu",
};
#define NTOWNS ((int)(sizeof TOWNS / sizeof TOWNS[0]))

static int lower(int ch) { return ch >= 'A' && ch <= 'Z' ? ch + 32 : ch; }

static int has(const char *name, const char *part)
{
    size_t n = strlen(name), w = strlen(part);
    for (size_t i = 0; i + w <= n; i++) {
        size_t k = 0;
        while (k < w && lower((unsigned char)name[i + k]) == (unsigned char)part[k]) k++;
        /* at the start of a word: "nara" is not in "Sanfrecce", but a town can be inside a longer word */
        if (k == w && (i == 0 || name[i - 1] == ' ')) return 1;
    }
    return 0;
}

int jap_vision_place(const char *name)
{
    for (int i = 0; name && i < NTOWNS; i++)
        if (has(name, TOWNS[i])) return i;
    return -1;
}

int jap_vision_regions(int n, const char *const *name, const unsigned *id, int *region)
{
    if (n < 2 || n > JAP_VISION_CLUBS || n % 2) return 0;
    int order[JAP_VISION_CLUBS], place[JAP_VISION_CLUBS];
    for (int i = 0; i < n; i++) {
        place[i] = jap_vision_place(name[i]);
        if (place[i] < 0) place[i] = NTOWNS;
        int j = i;
        for (; j > 0; j--) {
            int o = order[j - 1];
            if (place[o] < place[i] || (place[o] == place[i] && id[o] < id[i])) break;
            order[j] = o;
        }
        order[j] = i;
    }
    for (int k = 0; k < n; k++) region[order[k]] = k < n / 2 ? JAP_EAST : JAP_WEST;
    return 1;
}

int jap_vision_stage(int ties, int rank) { return ties - 1 - rank; }
int jap_vision_rank(int ties, int stage) { return ties - 1 - stage; }

void jap_vision_tie(int ties, int rank, int legs, int list[2])
{
    int east = rank, west = ties + rank;
    list[0] = legs == 2 ? west : east;
    list[1] = legs == 2 ? east : west;
}
