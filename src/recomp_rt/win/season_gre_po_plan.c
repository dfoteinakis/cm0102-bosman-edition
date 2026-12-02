/* The plans of the Greek play-offs and play-outs (0.7.4 slice 14). See season_gre_po_plan.h. */
#include "season_gre_po_plan.h"

#include <stddef.h>
#include <string.h>

static const struct {
    const char *file;
    int first, last;
    GrePoForm form;
    const char *part;           /* words of the row's playoffs text */
} FORMS[] = {
    {"gre_prm", 2007, 2016, GRE_PO_EUROPE, "2nd-5th: European play-off mini-league"},
    {"gre_second", 2009, 2009, GRE_PO_2009, "13th-16th: relegation play-out group"},
    {"gre_second", 2013, 2013, GRE_PO_2013, "top 4 of each group: promotion play-off round of 8"},
    {"gre_second", 2014, 2014, GRE_PO_2014, "top 3 of each group: promotion play-off round of 6"},
    {"gre_second", 2021, 2021, GRE_PO_2021, "group winners: title and promotion play-off"},
};

GrePoForm season_gre_po_form(const char *file, int season, const char *playoffs_text)
{
    for (size_t i = 0; file && playoffs_text && i < sizeof FORMS / sizeof FORMS[0]; i++)
        if (!strcmp(file, FORMS[i].file) && season >= FORMS[i].first && season <= FORMS[i].last &&
            strstr(playoffs_text, FORMS[i].part))
            return FORMS[i].form;
    return GRE_PO_NONE;
}

int season_gre_po_count(GrePoForm f)
{
    switch (f) {
    case GRE_PO_EUROPE: return 2;
    case GRE_PO_2009: return 3;
    case GRE_PO_2013: return 3;
    case GRE_PO_2014: return 4;
    case GRE_PO_2021: return 3;
    default: return 0;
    }
}

int season_gre_po_europe_divisor(int season) { return season <= 2007 ? 3 : 5; }

const char *season_gre_po_text(GrePoForm f, int season)
{
    switch (f) {
    case GRE_PO_EUROPE: return season_gre_po_europe_divisor(season) == 3 ? "2-5.group2.div3" : "2-5.group2.div5";
    case GRE_PO_2009: return "3-6.group2.div4.up1,13-16.group2.div4.down1";
    case GRE_PO_2013: return "1-4x2.group2.lead3div3+3.up2,3rd.v16.1n";
    case GRE_PO_2014: return "1-3x2.group2.lead3div3+3.up2,5-10x2.group2.down3";
    case GRE_PO_2021: return "1x2.title.2N,loser.v13.2l";
    default: return NULL;
    }
}

void season_gre_po_promotion_start(const int *points, int n, int *start)
{
    for (int i = 0; i < n; i++) {
        int lead = n >= 3 ? points[i] - points[2] : 0;
        start[i] = i < 2 && lead > 0 ? (2 * lead + 3) / 6 : 0;
        if (i == 0) start[i] += 3;
    }
}

void season_gre_po_relegation_start(const int *points, int n, int *start)
{
    for (int i = 0; i < n; i++) {
        int lead = n >= 5 ? points[i] - points[4] : 0;
        start[i] = lead > 0 ? (2 * lead + 4) / 5 : 0;
        if (i == 0) start[i] += 2;
    }
}

int season_gre_po_need_days(GrePoForm f)
{
    switch (f) {
    /* 14 rounds: 8 + 13 x 7 days, the advance and the tie on day 4 after it, the advance that settles. */
    case GRE_PO_2013: return 8 + 13 * 7 + 1 + 4 + 2;
    /* 10 rounds: 8 + 9 x 7 days and the advance that settles. */
    case GRE_PO_2014: return 8 + 9 * 7 + 2;
    default: return 0;
    }
}

int season_gre_po_tie(int season, int *legs, int *neutral, int *upper_first)
{
    /* 1 June 2003 at Volos and 30 May 2004 at the Makedonikos Stadium, one match; 2018/19 and 2020/21 the second tier's
     * club at home first (Platanias, Xanthi); 2019/20 the Super League's 13th (Xanthi). */
    *legs = 2, *neutral = 0, *upper_first = 0;
    switch (season) {
    case 2002:
    case 2003: *legs = 1, *neutral = 1; return 1;
    case 2019: *upper_first = 1; return 1;
    case 2018:
    case 2020: return 1;
    default: return 0;
    }
}
