/* The close season of a club with matches left (group close_season, tools/recomp/original_faults.py).
 *
 * key_nation_club_in_season 0x669bd0 (cdecl: club, &start, &end) answers from the season table entry of the club's
 * nation alone (0xb63d60, 0x48 bytes an entry, start +0x2a, end +0x39; 0x669c05..0x669c85), not from the club's
 * fixtures. So when the season of a club's nation ends before a European final, its players are in the close season
 * while it still plays. Two callers act on the players:
 * - Injury::update_player_fitness 0x62c680 (call 0x62c976): out of season it takes the days since the nation's end
 *   (0x62c9b1..0x62ca19) as days of rest at 55 fitness a day (0x62ccea), not the training of 0x62cb35.
 * - injury_player_in_close_season 0x62ce30 (call 0x62cf14): out of season, for 40 days after the end (0x62cf34), a
 *   player gets no training injury (Injury::daily_update 0x62b7b0 at 0x62ba7c).
 * In a game of the October 2026 database, Panathinaikos played its last league match on 7 May 2028, the Greek Cup
 * final on 17 May and the Champions League final on 27 May. The Greek entry ends on 18 May (day 138). From the 18th
 * the players lost 55 fitness a day, 10000 to 9505 by the final.
 *
 * Here, at those two calls only, a club that the original puts out of season stays in season while its season goes
 * on: it has a first-team fixture that is not a friendly in the GAP days up to the nation's end, and from there a run
 * of such fixtures, each at most GAP days after the one before, reaches today or a later day; today is at most
 * AFTER_END days after the nation's end. On the day of its last match the club is still in season, so its players
 * start that match rested. A pause of more than GAP days ends the club's season. So a club in the Intertoto Cup or the
 * qualifiers of June and July, weeks after its league, keeps the original's close season: a new game of 2001/02 has
 * no fixture of the season before, and in a game in progress the pause after the league is longer. The other callers
 * of 0x669bd0 (contracts, transfers, discipline, club_is_in_season 0x547770) keep the original's answer.
 *
 * The fixture search reads the store and allocates nothing (foreign_first_competitive_day, foreign.c). When the
 * group is on and the answer stays, the game is the original's. RECOMP_ORIGINAL_FAULTS=keep:close_season turns the
 * fix off. */
#include "win.h"

#include <stdio.h>

extern const uint32_t rt_site_fitness_season, rt_site_close_season_injury;

#define GAME_DATE 0xae2c90u   /* s16 day of the year from 0, s16 year */
#define GAP 21                /* days: the longest pause between two matches of a club that still plays */
#define AFTER_END 42          /* days after the end of the nation's season */
#define CACHE 16384           /* entries by club id: more than the clubs and national sides of a game */

static int ordinal(int year, int day)
{
    int y = year - 1;
    return 365 * y + y / 4 - y / 100 + y / 400 + day;
}

/* The answer of one club for one day, and the end for which the log has its line. */
typedef struct { uint32_t club; int today, end, answer, logged_end; } Entry;
static Entry cache[CACHE];

/* 1 when the club still plays: a run of competitive fixtures from the GAP days up to the end to today or later,
 * with no pause of more than GAP days. Both calls of a day (each player of the club) take the answer of the first. */
static int still_plays(uint32_t club, int day, int year, int today, int end, int end_day, int end_year)
{
    uint32_t id = rd32(g_mem, club);
    Entry *e = &cache[id % CACHE];
    if (e->club == club && e->today == today && e->end == end) return e->answer;
    if (e->club != club) e->logged_end = 0;
    e->club = club;
    e->today = today;
    e->end = end;
    /* days relative to today: the run starts at the first fixture of the GAP days up to the end */
    int at = foreign_first_competitive_day(club, day + (end - today) - GAP, year, GAP + 1);
    int last = at < 0 ? 0 : (end - today) - GAP + at;
    while (at >= 0 && last < 0) {
        at = foreign_first_competitive_day(club, day + last + 1, year, GAP);
        last += 1 + at;
    }
    e->answer = at >= 0 && last >= 0;
    if (e->answer && e->logged_end != end) {
        e->logged_end = end;
        fprintf(stderr, "recomp: close season: club %u plays on after its nation's end (day %d/%d) from day %d/%d\n",
                id, end_day, end_year, day, year);
    }
    return e->answer;
}

void o_00669bd0(void);

RT_WRAP(00669bd0, key_nation_club_in_season)
{
    uint32_t ret = rd32(g_mem, cpu.esp), club = rt_arg(0), end_date = rt_arg(2);
    o_00669bd0();
    if (cpu.eax || rt_unwinding || (ret != rt_site_fitness_season && ret != rt_site_close_season_injury) ||
        club < 0x10000u || end_date < 0x10000u || !win_close_season_fix_on())
        return;
    int day = (int16_t)rd16(g_mem, GAME_DATE), year = (int16_t)rd16(g_mem, GAME_DATE + 2);
    int today = ordinal(year, day);
    int end_day = (int16_t)rd16(g_mem, end_date), end_year = (int16_t)rd16(g_mem, end_date + 2);
    int end = ordinal(end_year, end_day);
    if (today < end || today - end > AFTER_END) return;
    if (still_plays(club, day, year, today, end, end_day, end_year)) cpu.eax = 1;
}
