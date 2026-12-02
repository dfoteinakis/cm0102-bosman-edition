/* The CONCACAF Champions Cup in its real form of each edition (0.7.4 slice 28, item C29, issue 193): the ConChamp
 * object plays the chain of its year (season_club_chain.h, file con_champ). Research, sources and decisions:
 * docs/research/2026-12-02-concacaf-ofc.md.
 *
 * The class (ConChamp, a Cup, vtable 0x968aa0). The constructor 0x4c0c40 sets +0x2c = 0 (0x4c0c9b) and +0x30 = -1,
 * loads a save (0x4c0cb3) or makes the club list +0xa7 of +0x3e clubs (0x4c0cc0..0x4c0cd4) and the round table
 * through vtable +0x3c (stage -1, &+0x3c, &+0x3a, 0x4c0d22), then map_fixture_tree 0x518790 (0x4c0d2d).
 * start_new_season 0x4c1440 frees the list and the table, adds 1 to +0x40 (0x4c14e2), clears +0xb1 (0x4c14ef), makes
 * the list again (0x4c14f5) and calls slots 35 (set_up_rounds 0x4c15f0: the same +0x3c call) and 37. The list gets its
 * clubs at the first update while its first place is empty (update_for_date 0x4c1620: 0x4c1637, 0x4c164a), which then
 * runs Cup::update_for_date 0x51f890. Slot 10 (advance_stage) is the empty 0x5a8f60, slot 12 the Cup's honours
 * 0x519a90, slot 17 0x519890 and slot 18 Comp's 0x48c6d0, which takes a group item with no tie (0x48c6d7).
 *
 * In a season with a chain:
 *   - the club count (seasons.py, 0x4c0cc2, 0x4c0cc4, 0x4c11af) is the chain's list;
 *   - the picker gives the chain's clubs: the clubs of each nation of the row in the order of their league (the MLS
 *     and the US Open Cup winners first, as the original's slots; a nation with no league in the game by reputation),
 *     CAM and CAR the clubs of Central America (nation +0x75 = 7, 0x4c125f, without Mexico, the United States and
 *     Canada) and of the Caribbean (6, 0x4c1285) by reputation; a place with no club of its nation goes to its region, then to North America (L5, logged);
 *   - the round table is one round that the cup never plays, and the stages of the chain play
 *     (season_club_chain_game.c), through the wraps of 0x5a8f60 and 0x519a90 (season_uefa_cup.c) and 0x519890
 *     (season_cup_groups.c);
 *   - the next edition starts on its own day, 25 days before its first match (season_chain_start), and its clubs are
 *     picked again 12 days before it. */
#include "win.h"
#include "season.h"
#include "season_change.h"
#include "season_club_chain_game.h"
#include "season_club_editions.h"
#include "season_comps.h"
#include "season_con_champ.h"
#include "season_shape.h"
#include "season_uefa_days.h"

#include <stdio.h>
#include <string.h>

#define FILE_NAME "con_champ"
#define VTABLE 0x968aa0u
#define YEAR_AT 0x40u
#define STAGE_NOW 0x30u
#define TEAMS 0x3eu
#define TEAM_LIST 0xa7u
#define ROUND_COUNT 0x3cu
#define ROUND_SIZE 0x68u
#define CLUBS 0xae23b4u
#define CLUB_TABLE_COUNT 0xae235cu
#define NATION_COUNT 0xae2350u
#define CLUB_ROW 0x245u
#define CLUB_NATION 0x53u
#define CLUB_REPUTATION 0x80u
#define NATION_REGION 0x75u             /* 7 North and Central America, 6 the Caribbean (0x4c125f, 0x4c1285) */
#define CONT_NORTH_AMERICA 0x9cfa14u
#define ORIGINAL 8

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

int season_con_champ_is(uint32_t obj) { return readable(obj) && rd32(g_mem, obj) == VTABLE; }

static const SeasonChain *chain(uint32_t obj) { return season_con_champ_is(obj) ? season_chain_for(obj, FILE_NAME) : NULL; }

const SeasonChain *season_con_champ_playing(uint32_t obj)
{
    return season_con_champ_is(obj) ? season_chain_playing(obj, FILE_NAME) : NULL;
}

int season_con_champ_clubs(int year)
{
    const SeasonChain *c = season_chain_on() ? season_chain(FILE_NAME, season_rule_year(year)) : NULL;
    int n = c ? season_chain_list(c) : 0;
    return c && n < ORIGINAL ? ORIGINAL : n;
}

static uint32_t call_cdecl(uint32_t fn, int nargs, const uint32_t *args)
{
    Cpu saved = cpu;
    uint32_t r = rt_callback(fn, nargs, args);
    if (!rt_unwinding) cpu = saved;
    return r;
}

static int listed(const uint32_t *c, int n, uint32_t club)
{
    for (int i = 0; i < n; i++)
        if (c[i] == club) return 1;
    return 0;
}

static int region_of(uint32_t club)
{
    uint32_t nation = readable(club) ? rd32(g_mem, club + CLUB_NATION) : 0;
    if (!readable(nation) || nation == season_chain_nation("MEX") || nation == season_chain_nation("USA") ||
        nation == season_chain_nation("CAN"))
        return -1;
    return g_mem[nation + NATION_REGION];
}

/* The club of a region (nation +0x75) with the highest reputation that is not in skip, or 0. */
static uint32_t region_club(int region, const uint32_t *skip, int n)
{
    uint32_t clubs = rd32(g_mem, CLUBS), best = 0;
    int32_t count = (int32_t)rd32(g_mem, CLUB_TABLE_COUNT) - 2 * (int32_t)rd32(g_mem, NATION_COUNT);
    int best_rep = -100000;
    for (int32_t i = 0; clubs && i < count; i++) {
        uint32_t c = clubs + (uint32_t)i * CLUB_ROW;
        int rep = (int16_t)rd16(g_mem, c + CLUB_REPUTATION);
        if (rep > best_rep && region_of(c) == region && !listed(skip, n, c)) best = c, best_rep = rep;
    }
    return best;
}

static int region_code(const char *code)
{
    return !strcmp(code, "CAM") ? 7 : !strcmp(code, "CAR") ? 6 : 0;
}

/* The next club of a code of the row. first[]: the MLS and US Open Cup winners that the original picked. */
static uint32_t code_club(const char *code, const uint32_t *first, int nf, const uint32_t *used, int n)
{
    int region = region_code(code);
    if (region) return region_club(region, used, n);
    uint32_t nation = season_chain_nation(code);
    if (!nation) return 0;
    for (int i = 0; i < nf && !strcmp(code, "USA"); i++)
        if (first[i] && rd32(g_mem, first[i] + CLUB_NATION) == nation && !listed(used, n, first[i])) return first[i];
    return season_club_next_of_nation(nation, used, n);
}

uint32_t season_con_champ_spare(int region, const uint32_t *skip, int n)
{
    uint32_t c = region ? region_club(region, skip, n) : 0;
    return c ? c : season_comps_top_club(CONT_NORTH_AMERICA, skip, n);
}

/* The club list of the chain into the object's list (its +0x3e places). Returns 1 when it wrote one. */
static int fill(uint32_t obj, const SeasonChain *c)
{
    uint32_t list = rd32(g_mem, obj + TEAM_LIST), out[CHAIN_CLUBS] = {0}, used[CHAIN_CLUBS], first[ORIGINAL];
    int n = season_chain_list(c), un = 0, nf = 0, open = 0, year = (int16_t)rd16(g_mem, obj + YEAR_AT);
    if (!readable(list) || (int16_t)rd16(g_mem, obj + TEAMS) < n || n > CHAIN_CLUBS) return 0;
    for (int i = 0; i < ORIGINAL; i++)
        if (readable(rd32(g_mem, list + 6u * (uint32_t)i))) first[nf++] = rd32(g_mem, list + 6u * (uint32_t)i);
    for (int pass = 0; pass < 2; pass++)                    /* the nations' own clubs, then the places left open */
        for (int ph = c->phases - 1; ph >= 0; ph--)         /* the last phase takes the best clubs of a nation */
            for (int k = c->steps[ph] - 1; k >= 0; k--) {
                const ChainStep *s = &c->step[ph][k];
                int at = season_chain_list_at(c, ph, k);
                for (int i = 0; i < s->srcs; i++) {
                    if (s->src[i].kind != 'n') continue;
                    for (int j = 0; j < s->src[i].count && at < n; j++, at++) {
                        if (out[at]) continue;
                        const char *code = s->src[i].nation;
                        uint32_t club;
                        if (pass) {
                            uint32_t nation = season_chain_nation(code);
                            int region = region_code(code) ? region_code(code) : nation ? g_mem[nation + NATION_REGION] : 0;
                            if (!strcmp(code, "MEX") || !strcmp(code, "USA") || !strcmp(code, "CAN")) region = 0;
                            club = season_con_champ_spare(region == 6 || region == 7 ? region : 0, used, un);
                            open++;
                            fprintf(stderr, "recomp: concacaf champions %d: %.50s takes a place of %s\n", year,
                                    club ? win_str(club + 4) : "none", code);
                        } else {
                            club = code_club(code, first, nf, used, un);
                        }
                        if (club) out[at] = used[un++] = club;
                    }
                }
            }
    for (int i = 0; i < (int16_t)rd16(g_mem, obj + TEAMS); i++) {
        uint32_t e = list + 6u * (uint32_t)i;
        wr32(g_mem, e, i < n ? out[i] : 0);
        g_mem[e + 4] = g_mem[e + 5] = 0;
    }
    fprintf(stderr, "recomp: concacaf champions %d: %d clubs for the chain, %d open places\n", year, n, open);
    return 1;
}

int season_con_champ_pick(uint32_t obj)
{
    const SeasonChain *c = chain(obj);
    return c ? fill(obj, c) : 0;
}

/* Each day, before Cup::update_for_date of the object (season_uefa_qual.c). */
void season_con_champ_update(uint32_t obj)
{
    if (!season_con_champ_is(obj) || !season_chain_on()) return;
    const SeasonChain *c = season_con_champ_playing(obj);
    season_chain_start(obj, FILE_NAME);
    if (rt_unwinding || !c || c != season_con_champ_playing(obj) || (int32_t)rd32(g_mem, obj + STAGE_NOW) != -1) return;
    if (season_chain_today() != season_chain_first_day(FILE_NAME, (int16_t)rd16(g_mem, obj + YEAR_AT)) - 12) return;
    Cpu saved = cpu;
    cpu.ecx = obj;
    rt_callback(0x004c11a0u, 0, NULL);                      /* the clubs of the season that ended (the picker's wrap) */
    if (!rt_unwinding) cpu = saved;
}

/* After create_round_table 0x4c0f00 (its wrap in season_club_cups.c), the class's table in cpu.eax: in a chain season
 * the one round that the cup never plays. Returns 1 when it gave one. */
int season_con_champ_rounds(uint32_t obj, int stage, uint32_t count_ptr)
{
    if (!season_con_champ_is(obj) || stage != -1) return 0;
    int set_up = count_ptr == obj + ROUND_COUNT;
    const SeasonChain *c = set_up ? chain(obj) : season_con_champ_playing(obj);
    Cpu saved = cpu;
    if (!c) {
        if (set_up && season_chain_on()) season_chain_set_up(obj, NULL, 0);        /* the class's stages (0x4c0c9b) */
        if (!rt_unwinding) cpu = saved;
        return 0;
    }
    uint32_t tmpl = cpu.eax;
    int y = (int16_t)rd16(g_mem, obj + YEAR_AT), n = season_chain_list(c), year, month, d;
    if (!readable(tmpl) || n < 2) return 0;
    uint32_t a[1] = {ROUND_SIZE};
    uint32_t t = call_cdecl(0x944e46u, 1, a);
    if (rt_unwinding || !readable(t)) return 0;
    memcpy(g_mem + t, g_mem + tmpl, ROUND_SIZE);
    season_from_abs_day(season_chain_first_day(FILE_NAME, y), &year, &month, &d);
    int doy = season_club_day_of_year(d, month, year), draw = doy - 7, dyear = year;
    if (draw < 0) dyear--, draw += 365 + season_club_is_leap(dyear);
    wr16(g_mem, t + 0x00, (uint16_t)draw);
    g_mem[t + 0x02] = (uint8_t)(dyear - y);
    wr16(g_mem, t + 0x03, (uint16_t)doy);
    g_mem[t + 0x05] = (uint8_t)(year - y);
    wr16(g_mem, t + 0x07, 10);
    wr16(g_mem, t + 0x09, 0);
    wr16(g_mem, t + 0x0d, 3);
    wr16(g_mem, t + 0x0f, 0);
    wr16(g_mem, t + 0x18, (uint16_t)(n & ~1));
    wr16(g_mem, t + 0x1a, (uint16_t)(n / 2));
    wr16(g_mem, t + 0x1c, (uint16_t)(n & ~1));
    wr16(g_mem, t + 0x1e, 0);
    g_mem[t + 0x20] = 0;
    g_mem[t + 0x21] = 1;
    g_mem[t + 0x22] = 0;
    a[0] = tmpl;
    call_cdecl(0x9452cau, 1, a);
    if (rt_unwinding) return 1;
    if (readable(count_ptr)) wr16(g_mem, count_ptr, 1);
    if (set_up) {
        char form[200];
        season_chain_set_up(obj, c, 0);
        if (rt_unwinding) return 1;
        season_chain_form(c, form, sizeof form);
        season_shape_form(obj, season_chain_year(obj), form);
    }
    cpu = saved;
    cpu.eax = t;
    return 1;
}

/* Slot 10 of the object (the wrap of 0x5a8f60). */
int season_con_champ_advance(uint32_t obj)
{
    const SeasonChain *c = season_con_champ_playing(obj);
    if (c) season_chain_advance(obj, c);
    return c != NULL;
}

/* Slot 12 (the wrap of 0x519a90): the final's stage, or 0. */
uint32_t season_con_champ_final(uint32_t obj)
{
    const SeasonChain *c = season_con_champ_playing(obj);
    return c ? season_chain_last(obj, c) : 0;
}
