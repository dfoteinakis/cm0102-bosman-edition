/* The Japanese transition season of 2026 in the game (season_jap_vision.c; 0.7.4 slice 22, item S05). */
#ifndef RECOMP_SEASON_JAP_VISION_H
#define RECOMP_SEASON_JAP_VISION_H

#include <stdint.h>

/* season_sizes.c: 1 when a J1 or J2 of n clubs plays the two regions of the transition season, with their sizes. */
int season_jap_vision_regions(uint32_t obj, int n, int *east, int *west);

/* Before the rules of a new edition (season_sizes_rules): a J2 that the transition season left takes its one table back
 * (JapJ2::start_new_season 0x6651f0 keeps the stage count; JapJ1's 0x6636d0 writes 3). The ties' stages stay in the heap,
 * as the K League's. A J2 of the transition season is the only one with no champion row (+0xd9 0x1) and 4 stages or more. */
void season_jap_vision_reset(uint32_t obj);

/* After set_up_rules (season_sizes_asia_rules): 1 when the edition is the transition season (its rules are set). */
int season_jap_vision_rules(uint32_t obj);

/* The wrap of League::create_fixtures 0x6835c0 (season_uefa_league.c): the fixed list of the regions, or 0. */
uint32_t season_jap_vision_fixtures(uint32_t league);
void season_jap_vision_fixtures_end(void);
int season_jap_vision_drop_fixture(uint32_t fixture);

/* The wrap of League::add_result 0x685d30 (season_kor_stages.c), after the original: the shoot-out's points. */
void season_jap_vision_result(uint32_t league, uint32_t match);

/* advance_stage: 1 when the league is in the transition season (its ties made once). */
int season_jap_vision_advance(uint32_t league);

/* The result handler +0x44: 1 when the stage is a tie of the transition season. */
int season_jap_vision_status(uint32_t league, int stage, int code, uint32_t club);

/* JapJ1's news: the stage that the class's texts know for a tie (2 the final, 3 none), or -1. */
int season_jap_vision_news(uint32_t league, int stage);

/* JapJ1's honours: 1 when the final of the transition season gave them. The League's (J2): the rows swapped. */
int season_jap_vision_honours(uint32_t league);
int season_jap_vision_rows(uint32_t league, uint32_t *saved, int max);

/* After League::record_final_positions 0x68aa30: places by the ties. */
void season_jap_vision_places(uint32_t league);

/* 1 for a J1 of the transition season: one table (season_sizes_asia.c). */
int season_jap_vision_live(uint32_t league);

/* The table order: after a load, and for the comparators' global (season_split.c). */
void season_jap_vision_loaded(uint32_t league);
int season_jap_vision_sort_order(uint32_t league);

#endif
