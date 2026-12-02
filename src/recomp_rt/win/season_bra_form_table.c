/* Made by tools/seasons/make_bra_formats.py from docs/research/bra-states: do not edit by hand. */
#include "season_bra_form.h"

#include <string.h>

const BraForm season_bra_forms[] = {
    {.uf = "mg", .season = 2004, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .usual = 1,
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
     }},
    {.uf = "mg", .season = 2005, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2006, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .usual = 1,
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
     }},
    {.uf = "mg", .season = 2007, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .usual = 1,
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
     }},
    {.uf = "mg", .season = 2011, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .usual = 1,
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
     }},
    {.uf = "mg", .season = 2012, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2013, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .usual = 1,
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_USUAL, .rank = 1},
     }},
    {.uf = "mg", .season = 2014, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2015, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2016, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2017, .clubs = 12, .stages = 4, .champions = 1, .champion = {{3, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "Q", .kind = BRA_TIES, .from_count = 8, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 8, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 5, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 7, 0}, {0, BRA_PLACE, 3, 0}, {0, BRA_PLACE, 6, 0}}, .legs = 1, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_PENS, .rank = 1},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}, {1, BRA_WIN, 3, 0}, {1, BRA_WIN, 4, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{2, BRA_WIN, 1, 0}, {2, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2018, .clubs = 12, .stages = 4, .champions = 1, .champion = {{3, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "Q", .kind = BRA_TIES, .from_count = 8, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 8, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 5, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 7, 0}, {0, BRA_PLACE, 3, 0}, {0, BRA_PLACE, 6, 0}}, .legs = 1, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_PENS, .rank = 1},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}, {1, BRA_WIN, 3, 0}, {1, BRA_WIN, 4, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{2, BRA_WIN, 1, 0}, {2, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2019, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2020, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2021, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 1, .size = {12}, .in = 1, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_PLACE, 1, 0}, {0, BRA_PLACE, 4, 0}, {0, BRA_PLACE, 2, 0}, {0, BRA_PLACE, 3, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 1, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_NEUTRAL, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2022, .clubs = 12, .stages = 4, .champions = 1, .champion = {{3, BRA_WIN, 1, 0}}, .downs = 2, .down = {{1, BRA_PLACE, 2, 0}, {1, BRA_PLACE, 3, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 3, .size = {4, 4, 4}, .in = 0, .out = 1},
         {.name = "R", .kind = BRA_TABLE, .from_count = 3, .from = {{0, BRA_PLACE, 10, 0}, {0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .groups = 1, .size = {3}, .in = 2, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_RANKED, 1, 1}, {0, BRA_RANKED, 2, 1}, {0, BRA_RANKED, 1, 2}, {0, BRA_RANKED, 1, 3}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{2, BRA_WIN, 1, 0}, {2, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2023, .clubs = 12, .stages = 4, .champions = 1, .champion = {{3, BRA_WIN, 1, 0}}, .downs = 2, .down = {{1, BRA_PLACE, 2, 0}, {1, BRA_PLACE, 3, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 3, .size = {4, 4, 4}, .in = 0, .out = 1},
         {.name = "R", .kind = BRA_TABLE, .from_count = 3, .from = {{0, BRA_PLACE, 10, 0}, {0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}}, .groups = 1, .size = {3}, .in = 2, .out = 0},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_RANKED, 1, 1}, {0, BRA_RANKED, 2, 1}, {0, BRA_RANKED, 1, 2}, {0, BRA_RANKED, 1, 3}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{2, BRA_WIN, 1, 0}, {2, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_BETTER, .rank = 1},
     }},
    {.uf = "mg", .season = 2024, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 3, .size = {4, 4, 4}, .in = 0, .out = 1},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_RANKED, 1, 1}, {0, BRA_RANKED, 2, 1}, {0, BRA_RANKED, 1, 2}, {0, BRA_RANKED, 1, 3}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_PENS, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_PENS, .rank = BRA_RANK_PLACE | 1},
     }},
    {.uf = "mg", .season = 2025, .clubs = 12, .stages = 3, .champions = 1, .champion = {{2, BRA_WIN, 1, 0}}, .downs = 2, .down = {{0, BRA_PLACE, 11, 0}, {0, BRA_PLACE, 12, 0}},
     .stage = {
         {.name = "A", .kind = BRA_TABLE, .all = 1, .groups = 3, .size = {4, 4, 4}, .in = 0, .out = 1},
         {.name = "S", .kind = BRA_TIES, .from_count = 4, .from = {{0, BRA_RANKED, 1, 1}, {0, BRA_RANKED, 2, 1}, {0, BRA_RANKED, 1, 2}, {0, BRA_RANKED, 1, 3}}, .legs = 2, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_BETTER, .level = BRA_LV_PENS, .rank = 1},
         {.name = "F", .kind = BRA_TIES, .from_count = 2, .from = {{1, BRA_WIN, 1, 0}, {1, BRA_WIN, 2, 0}}, .legs = 1, .pair = BRA_PAIR_LISTED, .home = BRA_HOME_NEUTRAL, .level = BRA_LV_PENS, .rank = 1},
     }},
};
const int season_bra_form_count = 19;

const BraForm *season_bra_form_find(const char *uf, int season)
{
    for (int i = 0; i < season_bra_form_count; i++)
        if (season_bra_forms[i].season == season && !strcmp(season_bra_forms[i].uf, uf)) return &season_bra_forms[i];
    return NULL;
}
