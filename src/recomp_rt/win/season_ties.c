/* The tie rules of a cup round by season (0.7.4 slice 7, issues 223 and 224, decision L11; season_tie_rules.h).
 * Evidence: docs/research/2026-12-01-tie-rules.md.
 *
 * How the original plays a tie. A round of a cup is a record of 0x68 bytes in the table at cup+0xa3. Three of its
 * words are the match flags (docs/research/2026-10-17-cup-round-record.md, sections 1 and 2): +0x0d for the first
 * match (both legs of a two-leg tie), copied whole to fixture+0x38 by Cup::create_tie_fixtures 0x51cb90 (at
 * 0x51cd1d); +0x0f for the deciding match, OR'd into the second leg after the first (apply_round_rules 0x521d60,
 * 0x521d76) or used for the first replay (0x51a9f0); +0x11 for a second replay or the play-off after two legs
 * (0x51aa26, 0x51ae44). Bit 0x80 is the golden goal: CM3_MATCH_ENGINE::is_golden_goal_active 0x6d4250 tests it in
 * the fixture at 0x6d4269 (called at 0x706ea0, 0x70ae31 and 0x70c4dc). Bit 0x4 turns the away goals rule off: the
 * match engine 0x6bd930 (0x6bdab9, 0x6bdbc1) and the tie result code of the Cup (0x51f751) test it. Bit 0x4000 counts
 * away goals only after extra time. The classes write the words when they make their round table (the club
 * competitions with the golden goal: the list in the research note, for example 0x83 at 0x5844e5 for the Champions
 * League final and at 0x57a4be for the Super Cup).
 *
 * This file. Before the original's create_tie_fixtures makes the fixtures of a round (the wrap is in
 * season_kind_cup_breaks.c), the three words of the round get the season's rules: no golden goal from the season
 * the table gives (the IFAB end of 2004 for every competition, UEFA's silver goal of 2002/03 and 2003/04 as full
 * extra time), and the away goals rule on or off in a round of two legs. Every later read of the round (the second
 * leg, a replay, the play-off) then has the rules too, and the fixture screen shows them. The words are changed in
 * the record, so a saved game keeps them. A knockout stage (Cup_Stage, vtable 0x969468, made by Cup_Stage::Cup_Stage
 * 0x522e00) has no class of its own: its competition is the object of its record in the competition table (the
 * record id at record+0, the same record at +0x4 of both).
 *
 * It acts only in a season game (start year not 2001, or changing rules on, as the substitutes kind), never in the
 * base game, and not with RECOMP_SEASON_CODE=off. The season is the start year with changing rules off (Q232), else
 * the competition's year (+0x40). */
#include "win.h"
#include "season.h"
#include "season_change.h"
#include "season_tie_rules.h"

#include <stdio.h>
#include <string.h>

#define COMP_TABLE 0xadadfcu            /* Comp **, one slot per competition record id */
#define COMP_RECORD 0x04u               /* the competition record */
#define COMP_YEAR 0x40u                 /* s16 */
#define CUP_ROUNDS 0x3cu                /* s16: the round count */
#define CUP_ROUND_TABLE 0xa3u           /* the round records */
#define ROUND_SIZE 0x68u
#define ROUND_CODE 0x07u                /* s16: 150 the final, 130 the semi-finals */
#define ROUND_FIRST 0x0du
#define ROUND_DECIDING 0x0fu
#define ROUND_SECOND 0x11u
#define ROUND_LEGS 0x21u
#define RECORD_IDS 4096                 /* far above the record count of any database */

static int readable(uint32_t p) { return p >= 0x10000u && p < 0xfff00000u; }

static int active(void)
{
    return season_code_on() && (season_start_year() != SEASON_FIRST_YEAR || season_changing_rules());
}

/* The competition whose rules the cup plays: the cup itself, or for a knockout stage of no class the object of its
 * record. NULL file when none is known. */
static uint32_t competition(uint32_t cup, const char **file)
{
    *file = season_change_file(cup);
    if (strcmp(*file, "?")) return cup;
    uint32_t rec = rd32(g_mem, cup + COMP_RECORD), table = rd32(g_mem, COMP_TABLE);
    if (!readable(rec) || !readable(table)) return 0;
    uint32_t id = rd32(g_mem, rec);
    if (id >= RECORD_IDS) return 0;
    uint32_t parent = rd32(g_mem, table + 4u * id);
    if (!readable(parent) || parent == cup || rd32(g_mem, parent + COMP_RECORD) != rec) return 0;
    *file = season_change_file(parent);
    return strcmp(*file, "?") ? parent : 0;
}

static const char *golden_word(int g)
{
    return g == SEASON_TIE_NONE ? "none" : g == SEASON_TIE_SILVER ? "silver goal, played as full extra time" :
           g == SEASON_TIE_GOLDEN ? "golden" : "kept";
}

void season_ties_round(uint32_t cup, int round)
{
    if (!active() || !readable(cup)) return;
    int rounds = (int16_t)rd16(g_mem, cup + CUP_ROUNDS);
    uint32_t table = rd32(g_mem, cup + CUP_ROUND_TABLE);
    if (round < 0 || round >= rounds || rounds > 64 || !readable(table)) return;
    const char *file;
    uint32_t comp = competition(cup, &file);
    if (!comp) return;
    int season = season_rule_year((int16_t)rd16(g_mem, comp + COMP_YEAR));
    int golden = season_tie_golden(file, season), away = season_tie_away(file, season);
    if (golden == SEASON_TIE_KEEP && away == SEASON_TIE_KEEP) return;
    uint32_t r = table + ROUND_SIZE * (uint32_t)round;
    uint16_t first = (uint16_t)rd16(g_mem, r + ROUND_FIRST), deciding = (uint16_t)rd16(g_mem, r + ROUND_DECIDING);
    uint16_t second = (uint16_t)rd16(g_mem, r + ROUND_SECOND);
    uint16_t f = first, d = deciding, s = second;
    int legs = g_mem[r + ROUND_LEGS];
    if (!season_tie_round(golden, away, legs, &f, &d, &s)) return;
    wr16(g_mem, r + ROUND_FIRST, f);
    wr16(g_mem, r + ROUND_DECIDING, d);
    wr16(g_mem, r + ROUND_SECOND, s);
    fprintf(stderr, "recomp: ties: %s %d/%02d round %d (code %d, %d leg%s): flags %04x %04x %04x -> %04x %04x %04x "
            "(golden goal %s, away goals %s)\n", file, season, (season + 1) % 100, round,
            (int16_t)rd16(g_mem, r + ROUND_CODE), legs, legs == 2 ? "s" : "", first, deciding, second, f, d, s,
            golden_word(golden), away == SEASON_TIE_AWAY_NO ? "off" : away == SEASON_TIE_AWAY_YES ? "on" : "kept");
}
