/* Saved teams: two team sheets of the player's club, kept with the game and put back with one click (option
 * saved_teams, on by default). The request: maxevans60/cm0102-bosman-edition issue 67. Research:
 * docs/research/2026-12-03-saved-teams.md.
 *
 * The Assistant drop-down of the own squad screen (assistant.c) gets "Save as team 1" and "Save as team 2", and
 * "Load team 1" and "Load team 2" for a team that is saved. The items act on the club and the team (first team or
 * reserves) of the screen.
 *
 * A team sheet is the selection record of the club team in the tactics store [0xde1d08]: 0x91 bytes at
 * [store +0x601] + index * 0x91, the index from Tactics::get_club_tactics_index 0x8982b0 (club +0 for the first team,
 * 0x8983e0). It holds the 20 slots (+0x02, a staff id each, -1 empty; 0x8968f0), the captain (+0x52; 0x8976a0),
 * the two playmakers (+0x56; 0x897dc0), the set piece takers (+0x5e, 5 roles x 2 choices, (role * 2 + choice) * 4;
 * 0x897990) and the slots of the 11 penalty shootout kicks (+0x86, a byte each; 0x898040). The original copies the
 * record out and back with Tactics::copy_selection_record 0x8983f0 and Tactics::store_selection_record 0x8984d0
 * (thiscall (club, buffer, team), ret 0xc), as the match does for each side (0x6dbafc, 0x6dbb6c). Save copies it
 * with 0x8983f0. Load writes it back with 0x8984d0 after these checks:
 *  - a player who is no longer in the club's squad leaves every place of the sheet: slot, captain, playmaker, set
 *    piece (the original's sheet loses him the same way when he goes, 0x896c60);
 *  - in the slots of the next match, a player who cannot play it leaves his slot (picker_fill, the test of the
 *    picks);
 *  - the empty places of the 11, and the sub slots that a player left, get the players of "Pick best team";
 *  - the captain stays when he is in the 11, else the 11 get the captain of the picks (picker_store_captain).
 * Before the write the undo copy of the selection goes, as for the picks (0x896fe0 (club, team, 0, 1)), so "Undo
 * clear" cannot put back an older team over the loaded one.
 *
 * A sheet keeps the 11 position masks of the tactic at its save (tactic +0x12d) and the tactic's name. When the
 * tactic of the load has other masks, a box says so: the players keep their slots, and a slot can now be another
 * position. The box also names the players out and in.
 *
 * The teams live in runtime memory, by club id (club +0), team and number. A save holds them in the part
 * bosman_teams.dat (save_part.c), added at the last part of the save (season.c save_last_part); a load reads it.
 * A game with no saved team writes no part, so its save is the same as without this code. The part, little
 * endian:
 *   +0  u32 format version (1)
 *   +4  u32 length of the part in bytes
 *   +8  u32 count of teams
 *   +12 the teams, TEAM_BYTES each: u32 club id, u32 team, u32 number (1 or 2), 11 u16 masks, 32 bytes tactic name
 *       (ended by 0), 0x91 bytes selection record.
 * A later version only adds fields after a team, makes TEAM_BYTES larger and keeps the length right.
 *
 * Memory: the texts and the record buffer are in runtime memory (win_static_alloc), never in the game's heap:
 * the game's results depend on the layout of its heap (assistant.c). The checks of the load skip the daily
 * fitness update, as the picks do (picker.c). */
#include "win.h"
#include "options.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STORE 0xde1d08u              /* the tactics store: this of 0x8983f0, 0x8984d0, 0x896fe0 */
#define COPY_RECORD 0x8983f0u        /* thiscall (club, buffer, team), ret 0xc: 1 when copied */
#define WRITE_RECORD 0x8984d0u       /* thiscall (club, buffer, team), ret 0xc: 1 when written */
#define CLEAR 0x896fe0u              /* thiscall (club, team, use undo, restore), ret 0x10 */
#define HUMANS 0xb63c98u             /* this of 0x5fbd00 */
#define TACTIC 0x5fbd00u             /* thiscall (manager), ret 4: the manager's active tactic block */
#define STAFF_BASE 0xae23bcu         /* the staff records, 0x6e bytes each (0x89699f..0x8969a6) */
#define STAFF_SIZE 0x6eu
#define PLAYER_DATA 0x61u
#define MANAGER 0xcfu                /* club: the manager staff record */
#define SQUAD 0xd7u                  /* club: 50 staff pointers */
#define MASKS 0x12du                 /* tactic block: 11 u16 position masks */
#define MESSAGE_BOX 0x005e8290u      /* cdecl (title, text, 0) */

#define RECORD_SIZE 0x91u
#define R_SLOTS 0x02u
#define R_CAPTAIN 0x52u
#define R_PLAYMAKERS 0x56u           /* 2 */
#define R_SET_PIECES 0x5eu           /* 10 */
#define SLOTS 20
#define XI 11

#define PART_NAME "bosman_teams.dat"
#define PART_VERSION 1u
#define PART_HEAD 12u
#define NAME_BYTES 32u
#define TEAM_BYTES (12u + 2u * XI + NAME_BYTES + RECORD_SIZE)
#define MAX_TEAMS 64                 /* 16 human managers x 2 teams x 2 numbers */
#define PART_MAX (PART_HEAD + MAX_TEAMS * 1024u)
#define BOX_TEXT 400u

typedef struct {
    uint32_t club_id, team, number;
    uint16_t masks[XI];
    char tactic[NAME_BYTES];
    uint8_t record[RECORD_SIZE];
} Saved;

static Saved teams[MAX_TEAMS];
static int team_count;

static uint32_t call_this(uint32_t fn, uint32_t self, int n, const uint32_t *args)
{
    Cpu saved = cpu;
    cpu.ecx = self;
    uint32_t r = rt_callback(fn, n, args);
    cpu = saved;
    return r;
}

static void put32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }
static uint32_t get32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

static Saved *find(uint32_t club, uint32_t team, uint32_t number)
{
    uint32_t id = rd32(g_mem, club);
    for (int i = 0; i < team_count; i++)
        if (teams[i].club_id == id && teams[i].team == team && teams[i].number == number) return &teams[i];
    return NULL;
}

/* The active tactic of the club's manager, 0 for none (a computer manager has none: tactics.c). */
static uint32_t tactic_of(uint32_t club)
{
    uint32_t manager = rd32(g_mem, club + MANAGER);
    uint32_t m[1] = {manager};
    return manager ? call_this(TACTIC, rd32(g_mem, HUMANS), 1, m) : 0;
}

static uint32_t staff_of(int32_t id) { return rd32(g_mem, STAFF_BASE) + (uint32_t)id * STAFF_SIZE; }

/* 1 when the staff id is a player in the club's squad (club +0xd7, as the picks read it). */
static int in_squad(uint32_t club, int32_t id)
{
    for (uint32_t i = 0; i < 50; i++) {
        uint32_t staff = rd32(g_mem, club + SQUAD + 4 * i);
        if (staff && rd32(g_mem, staff + PLAYER_DATA) && (int32_t)rd32(g_mem, staff) == id) return 1;
    }
    return 0;
}

/* A buffer of the record in game memory for the calls of the original: runtime memory, not the game's heap. */
static uint32_t record_buffer(void)
{
    static uint32_t at;
    if (!at) at = win_static_alloc(RECORD_SIZE);
    return at;
}

static void box(const char *text)
{
    static uint32_t title_at, text_at;
    if (!title_at) {
        title_at = win_static_alloc(16);
        text_at = win_static_alloc(BOX_TEXT);
        snprintf((char *)g_mem + title_at, 16, "Assistant");
    }
    snprintf((char *)g_mem + text_at, BOX_TEXT, "%s", text);
    fprintf(stderr, "recomp: saved teams box: %s\n", text);
    uint32_t args[3] = {title_at, text_at, 0};
    rt_callback(MESSAGE_BOX, 3, args);
}

/* The texts of the items, in runtime memory. A load item names the saved tactic when it is short. */
uint32_t saved_teams_item(uint32_t club, uint32_t team, int k)
{
    static uint32_t at[SAVED_TEAMS_ITEMS];
    if (!at[0])
        for (int i = 0; i < SAVED_TEAMS_ITEMS; i++) at[i] = win_static_alloc(64);
    if (k < 0 || k >= SAVED_TEAMS_ITEMS) return 0;
    char *text = (char *)g_mem + at[k];
    uint32_t number = (uint32_t)(k % 2) + 1;
    if (k < 2) {
        snprintf(text, 64, "Save as team %u", number);
        return at[k];
    }
    const Saved *t = find(club, team, number);
    if (!t) return 0;
    if (t->tactic[0] && strlen(t->tactic) <= 16) snprintf(text, 64, "Load team %u (%s)", number, t->tactic);
    else snprintf(text, 64, "Load team %u", number);
    return at[k];
}

static void log_ids(const char *what, uint32_t number, uint32_t club, uint32_t team, const uint8_t *record)
{
    fprintf(stderr, "recomp: saved teams: %s team %u of club %#x team %u: slots", what, number, club, team);
    for (uint32_t s = 0; s < SLOTS; s++) fprintf(stderr, " %d", (int32_t)get32(record + R_SLOTS + 4 * s));
    fprintf(stderr, " captain %d\n", (int32_t)get32(record + R_CAPTAIN));
}

static void save_team(uint32_t club, uint32_t team, uint32_t number)
{
    /* Test switch (tests/smoke/saved_teams_run.py): the item does nothing, but the screen is built again as
     * after a save, so a run with it compares with a run that saves a team. */
    if (getenv("RECOMP_SAVED_TEAMS_DRY")) {
        fprintf(stderr, "recomp: saved teams: dry save of team %u\n", number);
        return;
    }
    uint32_t buf = record_buffer();
    uint32_t a[3] = {club, buf, team};
    if (!call_this(COPY_RECORD, rd32(g_mem, STORE), 3, a)) {
        fprintf(stderr, "recomp: saved teams: no selection record for club %#x team %u\n", club, team);
        return;
    }
    int players = 0;
    for (uint32_t s = 0; s < SLOTS; s++) players += (int32_t)rd32(g_mem, buf + R_SLOTS + 4 * s) >= 0;
    if (!players) {
        fprintf(stderr, "recomp: saved teams: team %u not saved, no player is selected\n", number);
        box("No player is selected, so the team is not saved. Pick your team first.");
        return;
    }
    Saved *t = find(club, team, number);
    if (!t) {
        if (team_count >= MAX_TEAMS) {
            box("The team is not saved: the game holds too many saved teams.");
            return;
        }
        t = &teams[team_count++];
    }
    memset(t, 0, sizeof *t);
    t->club_id = rd32(g_mem, club);
    t->team = team;
    t->number = number;
    memcpy(t->record, g_mem + buf, RECORD_SIZE);
    uint32_t tactic = tactic_of(club);
    if (tactic) {
        for (uint32_t s = 0; s < XI; s++) t->masks[s] = rd16(g_mem, tactic + MASKS + 2 * s);
        snprintf(t->tactic, NAME_BYTES, "%s", (const char *)(g_mem + tactic));
    }
    log_ids("saved", number, club, team, t->record);
}

/* The name of a player for the box: the common name, else first and second name. */
static void name_of(int32_t id, char *out, size_t size)
{
    picker_staff_name(staff_of(id), out, size);
}

static void append(char *text, size_t size, const char *more)
{
    size_t n = strlen(text);
    if (n + 1 < size) snprintf(text + n, size - n, "%s", more);
}

static void load_team(uint32_t club, uint32_t team, uint32_t number)
{
    const Saved *t = find(club, team, number);
    if (!t) return;
    uint8_t record[RECORD_SIZE];
    memcpy(record, t->record, RECORD_SIZE);
    /* Test switch (tests/smoke/saved_teams_run.py): the player of slot n of the saved team is staff 0, a player
     * who is not in the squad, as after a transfer. */
    const char *gone = getenv("RECOMP_SAVED_TEAMS_GONE");
    if (gone && atoi(gone) >= 0 && atoi(gone) < SLOTS) put32(record + R_SLOTS + 4 * (uint32_t)atoi(gone), 0);

    /* A player who left the club leaves every place of the sheet (0x896c60 does so when a player goes): the
     * captain, the two playmakers and the ten set piece places lie one after the other. */
    _Static_assert(R_PLAYMAKERS == R_CAPTAIN + 4 && R_SET_PIECES == R_PLAYMAKERS + 8, "the places are contiguous");
    for (uint32_t at = R_CAPTAIN; at < R_SET_PIECES + 10 * 4; at += 4) {
        int32_t id = (int32_t)get32(record + at);
        if (id >= 0 && !in_squad(club, id)) put32(record + at, 0xffffffffu);
    }
    int32_t ids[SLOTS];
    for (uint32_t s = 0; s < SLOTS; s++) ids[s] = (int32_t)get32(record + R_SLOTS + 4 * s);
    PickFill fill;
    picker_fill(club, team, ids, &fill);
    for (uint32_t s = 0; s < SLOTS; s++) put32(record + R_SLOTS + 4 * s, (uint32_t)ids[s]);

    /* The captain stays when he plays; else the 11 get the captain of the picks after the write. */
    int32_t captain = (int32_t)get32(record + R_CAPTAIN);
    int keeps = 0;
    for (int s = 0; s < XI; s++) keeps |= captain >= 0 && ids[s] == captain;
    if (!keeps) put32(record + R_CAPTAIN, 0xffffffffu);

    uint32_t sel = rd32(g_mem, STORE), buf = record_buffer();
    uint32_t drop[4] = {club, team, 0, 1};
    call_this(CLEAR, sel, 4, drop);
    memcpy(g_mem + buf, record, RECORD_SIZE);
    uint32_t w[3] = {club, buf, team};
    if (!call_this(WRITE_RECORD, sel, 3, w)) {
        fprintf(stderr, "recomp: saved teams: the record of club %#x team %u was not written\n", club, team);
        return;
    }
    if (!keeps) {
        uint32_t xi[XI];
        for (int s = 0; s < XI; s++) xi[s] = ids[s] >= 0 ? staff_of(ids[s]) : 0;
        picker_store_captain(club, team, xi);
    }
    /* The log shows the record as the store holds it now (the smoke check compares it with the saved one). */
    uint32_t r[3] = {club, buf, team};
    if (call_this(COPY_RECORD, sel, 3, r)) memcpy(record, g_mem + buf, RECORD_SIZE);
    log_ids("loaded", number, club, team, record);
    fprintf(stderr, "recomp: saved teams: %d out, %d in, %d empty\n", fill.out_n, fill.in_n, fill.empty);

    /* The box: another formation, the players out and in, the empty places. */
    char text[BOX_TEXT] = "", part[128];
    uint32_t tactic = tactic_of(club);
    int other = 0;
    for (uint32_t s = 0; tactic && t->masks[0] && s < XI; s++) other |= rd16(g_mem, tactic + MASKS + 2 * s) != t->masks[s];
    if (other) {
        snprintf(part, sizeof part, "Team %u was saved with the tactic %s. Your tactic now has other positions, so "
                 "some players can play out of position. ", number, t->tactic[0] ? t->tactic : "(no name)");
        append(text, sizeof text, part);
    }
    if (fill.out_n) {
        static const char *const why[] = {"", "injured", "away with his national team", "cannot play",
                                          "left the club"};
        append(text, sizeof text, "Out: ");
        for (int i = 0; i < fill.out_n; i++) {
            char name[64];
            name_of(fill.out_id[i], name, sizeof name);
            snprintf(part, sizeof part, "%s%s (%s)", i ? ", " : "", name, why[fill.out_why[i]]);
            append(text, sizeof text, part);
        }
        append(text, sizeof text, ". ");
    }
    if (fill.in_n) {
        append(text, sizeof text, "In: ");
        for (int i = 0; i < fill.in_n; i++) {
            char name[64];
            picker_staff_name(fill.in_staff[i], name, sizeof name);
            snprintf(part, sizeof part, "%s%s", i ? ", " : "", name);
            append(text, sizeof text, part);
        }
        append(text, sizeof text, ". ");
    }
    if (fill.empty) {
        snprintf(part, sizeof part, "%d %s of the team %s empty: no player can play there.", fill.empty,
                 fill.empty == 1 ? "place" : "places", fill.empty == 1 ? "stays" : "stay");
        append(text, sizeof text, part);
    }
    if (text[0]) box(text);
}

void saved_teams_action(uint32_t club, uint32_t team, int k)
{
    if (k < 0 || k >= SAVED_TEAMS_ITEMS) return;
    uint32_t number = (uint32_t)(k % 2) + 1;
    if (k < 2) save_team(club, team, number);
    else load_team(club, team, number);
}

void saved_teams_reset(void)
{
    team_count = 0;
    memset(teams, 0, sizeof teams);
}

void saved_teams_loaded(const char *path)
{
    saved_teams_reset();
    char host[2048];
    uint8_t *data;
    uint32_t size;
    if (!win_existing_file(path, host, sizeof host)) return;
    int got = save_part_get(host, PART_NAME, PART_MAX, &data, &size);
    if (got < 0) fprintf(stderr, "cm0102_recomp: the saved teams of %s are damaged, so they are left out.\n", path);
    if (got <= 0) return;
    uint32_t form = size >= PART_HEAD ? get32(data) : 0, length = size >= PART_HEAD ? get32(data + 4) : 0;
    uint32_t count = size >= PART_HEAD ? get32(data + 8) : 0;
    /* A later version keeps the fields of version 1 first and makes each team longer. */
    int ok = form >= 1 && length <= size && length >= PART_HEAD && count <= MAX_TEAMS;
    uint32_t each = ok && count ? (length - PART_HEAD) / count : TEAM_BYTES;
    if (!ok || each < TEAM_BYTES || PART_HEAD + count * each > length) {
        fprintf(stderr, "cm0102_recomp: the saved teams of %s are damaged, so they are left out.\n", path);
        free(data);
        return;
    }
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *p = data + PART_HEAD + i * each;
        Saved *t = &teams[team_count];
        t->club_id = get32(p);
        t->team = get32(p + 4);
        t->number = get32(p + 8);
        if (t->number < 1 || t->number > 2) continue;
        for (uint32_t s = 0; s < XI; s++) memcpy(&t->masks[s], p + 12 + 2 * s, 2);
        memcpy(t->tactic, p + 12 + 2 * XI, NAME_BYTES);
        t->tactic[NAME_BYTES - 1] = 0;
        memcpy(t->record, p + 12 + 2 * XI + NAME_BYTES, RECORD_SIZE);
        team_count++;
    }
    free(data);
    fprintf(stderr, "recomp: saved teams: %d read from the save\n", team_count);
}

void saved_teams_saving(const char *path)
{
    if (!team_count) return;
    uint32_t size = PART_HEAD + (uint32_t)team_count * TEAM_BYTES;
    uint8_t *data = calloc(1, size);
    char host[2048];
    if (!data) return;
    put32(data, PART_VERSION);
    put32(data + 4, size);
    put32(data + 8, (uint32_t)team_count);
    for (int i = 0; i < team_count; i++) {
        uint8_t *p = data + PART_HEAD + (uint32_t)i * TEAM_BYTES;
        const Saved *t = &teams[i];
        put32(p, t->club_id);
        put32(p + 4, t->team);
        put32(p + 8, t->number);
        for (uint32_t s = 0; s < XI; s++) memcpy(p + 12 + 2 * s, &t->masks[s], 2);
        memcpy(p + 12 + 2 * XI, t->tactic, NAME_BYTES);
        memcpy(p + 12 + 2 * XI + NAME_BYTES, t->record, RECORD_SIZE);
    }
    if (!win_existing_file(path, host, sizeof host) || save_part_put(host, PART_NAME, data, size))
        fprintf(stderr, "cm0102_recomp: the saved teams could not be added to the save %s.\n", path);
    else
        fprintf(stderr, "recomp: saved teams: %d written to the save\n", team_count);
    free(data);
}
