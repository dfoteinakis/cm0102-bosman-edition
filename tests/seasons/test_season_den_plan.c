/* The Superliga's play-offs after its split and Norway's play-off by season (0.7.4 slice 15): season_den_plan.c and
 * season_nor_plan.c. The results played are the real ones of the season pages, so the clubs that go down and up must be
 * the real clubs. */
#include "season_den_plan.h"
#include "season_nor_plan.h"

#include <stdio.h>
#include <string.h>

static int failed;

static void is(const char *what, long got, long want)
{
    if (got == want) return;
    fprintf(stderr, "FAIL %s: got %ld, want %ld\n", what, got, want);
    failed = 1;
}

static void text(const char *what, const char *got, const char *want)
{
    if (!strcmp(got, want)) return;
    fprintf(stderr, "FAIL %s: got %s, want %s\n", what, got, want);
    failed = 1;
}

/* A model of the stages: the clubs by source, the winner of each pair, the cup winner. */
typedef struct {
    unsigned src[12], cup, pair[DEN_TIES_MAX][2], wins[16];
    int made, played, nwins;
} Model;

static unsigned m_club(void *c, int src) { return ((Model *)c)->src[src]; }
static int m_out(void *c, unsigned club) { return ((Model *)c)->cup == club; }
static int m_made(void *c, int slot, unsigned a, unsigned b)
{
    Model *m = c;
    return slot < m->made && m->pair[slot][0] == a && m->pair[slot][1] == b;
}
static int m_result(void *c, int slot, unsigned *w, unsigned *l)
{
    Model *m = c;
    if (slot >= m->played) return 0;
    for (int i = 0; i < m->nwins; i++)
        if (m->wins[i] == 100 * (unsigned)slot + m->pair[slot][0] || m->wins[i] == 100 * (unsigned)slot + m->pair[slot][1]) {
            *w = m->wins[i] % 100;
            *l = m->pair[slot][0] == *w ? m->pair[slot][1] : m->pair[slot][0];
            return 1;
        }
    return 0;
}

static void play(const DenPlan *p, Model *m, DenState *st)
{
    DenSide s = {m, m_club, m_out, m_made, m_result};
    for (int guard = 0; guard < 30; guard++) {
        season_den_walk(p, &s, st);
        if (st->next < p->n && st->a && st->b) {
            m->pair[m->made][0] = st->a, m->pair[m->made++][1] = st->b;
        } else if (m->played < m->made) {
            m->played++;
        } else {
            return;
        }
    }
}

/* Clubs: A1 to A4 10 to 13, B1 to B4 20 to 23, X 30, the 7th 31, the 1st Division's 2nd 42 and 3rd 43. */
static Model model(void)
{
    Model m;
    memset(&m, 0, sizeof m);
    for (int i = 0; i < 4; i++) m.src[DEN_A + i] = 10u + (unsigned)i, m.src[DEN_B + i] = 20u + (unsigned)i;
    m.src[DEN_X] = 30, m.src[DEN_P7] = 31, m.src[DEN_F2] = 42, m.src[DEN_F3] = 43;
    return m;
}

static void win(Model *m, int slot, unsigned club) { m->wins[m->nwins++] = 100u * (unsigned)slot + club; }

static void season_2016(void)
{
    DenPlan p;
    DenState st;
    is("2016 plan", season_den_plan(2016, 14, &p), 1);
    Model m = model();
    /* A: Randers, OB, Horsens, Esbjerg; B: Silkeborg, AaB, AGF, Viborg; X Midtjylland; Vendsyssel 2nd, Helsingør 3rd. */
    win(&m, 0, 10), win(&m, 1, 11), win(&m, 2, 22), win(&m, 3, 23);  /* Randers, OB, AGF, Viborg */
    win(&m, 4, 10), win(&m, 5, 22), win(&m, 6, 12);                  /* Randers, AGF, Horsens */
    win(&m, 7, 30), win(&m, 8, 43), win(&m, 9, 12);                  /* Midtjylland, Helsingør, Horsens */
    play(&p, &m, &st);
    is("2016 ties", m.made, 10);
    is("2016 R1 home first Esbjerg", m.pair[2][0], 13);
    is("2016 AGF v Viborg", m.pair[5][0] + m.pair[5][1], 45);
    is("2016 Midtjylland at home", m.pair[7][0], 30);
    is("2016 Helsingør at home first", m.pair[8][0], 43);
    is("2016 v Viborg", m.pair[8][1], 23);
    is("2016 Horsens at home first", m.pair[9][0], 12);
    is("2016 v Vendsyssel", m.pair[9][1], 42);
    DenSide s = {&m, m_club, m_out, m_made, m_result};
    is("2016 down 1 Esbjerg", season_den_source(&s, &st, p.down[0]), 13);
    is("2016 down 2 Viborg", season_den_source(&s, &st, p.down[1]), 23);
    is("2016 down 3 Vendsyssel stays", season_den_source(&s, &st, p.down[2]), 42);
}

static void season_2018(void)
{
    DenPlan p;
    DenState st;
    is("2018 plan", season_den_plan(2018, 14, &p), 1);
    Model m = model();
    /* A: AGF, SønderjyskE, Horsens, Vejle; B: Randers, AaB, Vendsyssel, Hobro; Viborg 2nd, Lyngby 3rd. */
    win(&m, 0, 10), win(&m, 1, 20), win(&m, 2, 12), win(&m, 3, 23), win(&m, 4, 20), win(&m, 5, 30);
    win(&m, 6, 43), win(&m, 7, 23);
    play(&p, &m, &st);
    DenSide s = {&m, m_club, m_out, m_made, m_result};
    is("2018 ties", m.made, 8);
    is("2018 Lyngby v Vendsyssel", m.pair[6][0] * 100 + m.pair[6][1], 4322);
    is("2018 Hobro v Viborg", m.pair[7][0] * 100 + m.pair[7][1], 2342);
    is("2018 down Vejle", season_den_source(&s, &st, p.down[0]), 13);
    is("2018 down Vendsyssel", season_den_source(&s, &st, p.down[1]), 22);
}

static void season_2019(void)
{
    DenPlan p;
    DenState st;
    is("2019 plan", season_den_plan(2019, 14, &p), 1);
    Model m = model();
    /* A: OB, SønderjyskE (cup winner), Lyngby, Silkeborg; B: Horsens, Randers, Hobro, Esbjerg. Horsens goes on. */
    m.cup = 11;
    win(&m, 0, 10), win(&m, 1, 12), win(&m, 2, 10), win(&m, 3, 30);
    play(&p, &m, &st);
    DenSide s = {&m, m_club, m_out, m_made, m_result};
    is("2019 ties (one not played)", m.made, 4);
    is("2019 no match", st.slot[1], -2);
    is("2019 OB v Horsens", m.pair[2][0] + m.pair[2][1], 30);
    is("2019 Silkeborg down", season_den_source(&s, &st, p.down[0]), 13);
    is("2019 Esbjerg down", season_den_source(&s, &st, p.down[1]), 23);
    is("2019 Hobro down", season_den_source(&s, &st, p.down[2]), 22);
    is("2019 AGF keeps the place", st.win[p.final], 30);
}

int main(void)
{
    DenPlan p;
    char buf[240];
    is("2015 none", season_den_plan(2015, 12, &p), 0);
    is("2016 of 12 none", season_den_plan(2016, 12, &p), 0);
    season_2016();
    season_2018();
    season_2019();
    for (int y = 2020; y <= 2030; y++) {
        is("2020 on", season_den_plan(y, 12, &p), 1);
        text("2020 text", season_den_text(&p, buf, sizeof buf), "0=Xv7.1");
    }
    is("2020 europe clubs", season_den_clubs(&p, DEN_EUROPE), 2);
    season_den_plan(2017, 14, &p);
    is("2017 europe clubs", season_den_clubs(&p, DEN_EUROPE), 5);
    is("2017 relegation clubs", season_den_clubs(&p, DEN_RELEGATION), 4);
    text("2017 text", season_den_text(&p, buf, sizeof buf),
         "0=B2vA1.2,1=A2vB1.2,2=A4vB3.2,3=B4vA3.2,4=W0vW1.2s,5=W2vW3.2s,6=L2vL3.2s,7=XvW4.1,8=F3vL5.2,9=W6vF2.2");
    /* No championship-round club with a place (no access list), then the cup winner as the winner of the two groups' ties. */
    {
        season_den_plan(2018, 14, &p);
        Model m = model();
        DenState st;
        m.src[DEN_X] = DEN_NONE;
        win(&m, 0, 10), win(&m, 1, 20), win(&m, 2, 12), win(&m, 3, 23), win(&m, 4, 20), win(&m, 5, 43), win(&m, 6, 23);
        play(&p, &m, &st);
        is("no X: the other ties", m.made, 7);
        is("no X: all resolved", st.next, p.n);
    }
    {
        season_den_plan(2020, 12, &p);
        Model m = model();
        DenState st;
        m.src[DEN_X] = DEN_NONE;
        play(&p, &m, &st);
        is("2020 no X", m.made * 10 + st.next, 1);
    }
    NorPlan n;
    is("Norway 2007", season_nor_plan(2007, &n), 0);
    is("Norway 2010", season_nor_plan(2010, &n), 0);
    for (int y = 2008; y <= 2028; y++) {
        if (!season_nor_plan(y, &n)) continue;
        is("Norway lower", n.lower, y <= 2009 ? 3 : 4);
        is("Norway rounds", n.rounds, y <= 2009 ? 2 : y <= 2017 ? 3 : 4);
        int left = 0;
        for (int r = 0; r < n.rounds; r++) {
            is("Norway round", n.clubs[r], left + n.add[r]);
            left = n.ties[r];
        }
        is("Norway one winner", left, 1);
    }
    season_nor_plan(2009, &n);
    text("Norway 2009", season_nor_text(&n, 0, buf, sizeof buf), "Uv5.1a,3v4.1a,W0vW1.2a");
    season_nor_plan(2019, &n);
    text("Norway 2019", season_nor_text(&n, 1, buf, sizeof buf), "5v6.1a,4vW0.1a,3vW1.1a,W2vU.1n");
    return failed;
}
