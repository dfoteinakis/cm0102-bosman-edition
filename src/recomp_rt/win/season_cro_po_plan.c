/* The plan of the Croatian promotion play-offs of two groups (0.7.4 slice 14). See season_cro_po.h; the sources are in
 * docs/research/2026-12-02-greece-croatia.md. */
#include "season_cro_po.h"

#include <stddef.h>
#include <string.h>

int season_cro_po_form(int season, const char *playoffs_text)
{
    if (!playoffs_text) return 0;
    if (season == 2001) return strstr(playoffs_text, "1st: promotion play-off") ? 1 : 0;
    if (season >= 2002 && season <= 2005)
        return strstr(playoffs_text, "1st of play-off group: promotion play-off") ? 2 : 0;
    return 0;
}

/* First legs: 28 May 2003 at Inker Zaprešić (South), 12 May 2004 at Međimurje (North), 24 May 2005 at Cibalia (North).
 * The tie of 2006 was cancelled (Belišće had no licence), and no source gives its host: the North, as the two before. */
int season_cro_po_south_first(int season) { return season == 2002; }

/* First legs: 10 June 2003 at Pomorac (Prva HNL), 21 May 2004 at Međimurje (Druga HNL), 1 June 2005 at Međimurje (Prva
 * HNL). 2001/02: both at the Druga HNL clubs (15 May 2002). The tie of 2006 was cancelled: as 2005. */
int season_cro_po_upper_first(int season) { return season == 2002 || season >= 2004; }

const char *season_cro_po_text(int season, int form)
{
    if (form == 1) return "N1vA11.2f,S1vA12.2f";
    if (form != 2) return NULL;
    if (season_cro_po_south_first(season)) return season_cro_po_upper_first(season) ? "N1vS1.2a,LvA11.2a" : "N1vS1.2a,LvA11.2f";
    return season_cro_po_upper_first(season) ? "N1vS1.2f,LvA11.2a" : "N1vS1.2f,LvA11.2f";
}
