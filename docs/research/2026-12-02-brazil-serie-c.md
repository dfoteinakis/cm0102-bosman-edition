# Brazil: the Campeonato Brasileiro Série C (0.7.4 slice 21b, item S16, issue 191)

Pages: pt.wikipedia.org "Campeonato Brasileiro de Futebol de <year> - Série C", 2002 to 2026, read on 2 December 2026 (the wikitext), and the templates "(fase final)" of 2012 to 2019. No page of 2027 exists. The rows bra-107 and bra-108 of the rules table give 2027 and 2028. Code: `src/recomp_rt/win/season_bra_third_plan.c` (the forms) and `season_bra_third.c`.

## Real forms

A row of the rules table holds the real season of the next year, and an edition of the game plays the row of its own real season.

| Real season | First phase | After it | Up | Down |
|---|---|---|---|---|
| 2002 | 61 clubs, 16 groups of 3 to 5 (5, 4, 3, 3, 4, 4, 4, 3, 4, 3, then 4) | ties of 32, 16 and 8, a group of 4 | 2 | 0 |
| 2003 | 93 clubs, 28 groups of 3 and 4 | ties of 56, 28 and 14, the best loser of the 14 plays on, ties of 8, a group of 4 | 2 | 0 |
| 2004 | 60 clubs, 16 groups (3, 2, 3, then 4) | as 2002 | 2 | 0 |
| 2005 | 63 clubs, 16 groups | as 2002 | 2 | 0 |
| 2006 to 2008 | 63, 64 and 63 clubs, 16 groups | 8 groups of 4, 4 groups of 4, a group of 8 | 4 | 0 |
| 2009, 2010 | 4 groups of 5 | quarter-finals, semi-finals, final | 4 | last of each group |
| 2011 | 4 groups of 5 | 2 groups of 4 (A and B, C and D), final | 4 | last of each group |
| 2012 to 2019 | 2 groups of 10 (2013: 11 and 10) | quarter-finals, semi-finals, final | 4 | 2 of each group (2013: 3 and 2) |
| 2020, 2021 | 2 groups of 10 | 2 groups of 4, final | 4 | 2 of each group |
| 2022 to 2025 | 20 clubs, one meeting | 2 groups of 4 (1 4 5 8 and 2 3 6 7), final | 4 | 4 |
| 2026, 2027 | 20 and 24 clubs, one meeting | as 2022 | 4 | 2 |
| 2028 | 2 groups of 14 | as 2021 | 4 | 3 of each group |

The groups and every later group play home and away. Every tie and final has two legs. The top 2 of each group play on to 2011, the top 4 from 2012, the top 8 of the table from 2022.

Evidence of the fields that the format texts do not give:

- The pairs. 2002: the 2nd of a group at home first to the 1st of the next group and the other way round, then the winners next to each other (every tie of the page fits). 2009 and 2010: A1 v B2, B1 v A2, C1 v D2, D1 v C2, semi-finals of the first two and the last two. 2007: groups 17 to 24 hold the 1st, 2nd, 1st and 2nd of four groups and the 2nd, 1st, 2nd and 1st, and groups 25 to 28 the same.
- The bracket of 2012 to 2014: A4 v B1 and A3 v B2 in one half, A2 v B3 and A1 v B4 in the other. 2015 to 2019: A1 v B4 and A3 v B2, A4 v B1 and A2 v B3 (the templates, with the group tables of the pages).
- The second phase of 2020: A1, A3, B2, B4 and A2, A4, B1, B3 (groups C and D of the page). 2021 has the same (the templates of its group tables). 2028 takes it (inference: "the current model").
- Away goals. 2002 has none (CENE 3-4 and 2-1 Brasiliense went to penalties). 2003 marks "gf". 2004: Parnahyba 1-1 and 0-0 Sampaio Corrêa with no penalties. 2005: Serra 4-3 and 1-2 Atlético Sorocaba. 2010 marks "gf". From 2018 there are none (the page of 2018 says so). A level tie then goes to penalties with no extra time.
- The second leg. The better campaign is at home in it (the 2nd named club of the templates and of the ties of 2002). The game counts the points of every match of the season: the tables and the legs.

Not from a source: the order of the groups (the game orders the clubs by state from north to south), the ties of 2003 to 2005 between groups next to each other where the draw of the real season crossed regions, the lists of 2005 and 2007.

## The clubs

Each start holds the Série A, B and C lists of the row that its edition plays (`season_clubs_list_season`). Edition 2008 plays row 2007, the real 2008. The research has no Série C list of the real 2005 and 2007. So a start in 2005 holds the list of 2006 and a start in 2007 the list of 2008, as before. The Série C holds the listed clubs that the database has and no other club (L28). Each database was read for each name that the list gives, for the name that every other list gives to the same club, and for the main word of the name:

| Start | Database | Real | Game | Clubs that the database does not hold |
|---|---|---|---|---|
| 2001, 2002 | 3.9.68; Summer 2002 | 61 | 54 | CFZ de Brasília, Grêmio Esportivo Anápolis, Palmeiras Nordeste, Santa Inês, São Gabriel (EC), Tocantins-MA, Ulbra |
| 2003 | October 2003 | 93 | 79 | Amazônia, Canoas, CFZ de Brasília, Chapadão, Chapadinha, Cuiabá, Grêmio Jaciara, Rio Branco de Andradas, CE Rio Branco, RS Futebol, Santa Inês, Sertãozinho, Taveirópolis, Viana |
| 2004 | Summer 2004 | 60 | 47 | Atlético de Ibirama, CFZ de Brasília, Chapadão, Cianorte, Coruripe, Cuiabá, Grêmio Coariense, Itacuruba, Lages, Limoeiro, Parnahyba, Trem, Ulbra |
| 2005 | September 2005 | 63 | 46 | ADAP, Amapá, Ananindeua, Araguaína, Chapadão, Coruripe, Coxim, Grêmio Barueri, Icasa, Ipitanga, Luziânia, Pirambu, Senador Guiomard, Ulbra, Ulbra Ji-Paraná, Vitória-ES, SE Ypiranga |
| 2006 | Summer 2006 | 63 | 51 | ADAP, Chapadão, Corinthians Paranaense, Coxim, Ipitanga, Luziânia, Operário FC Ltda (two clubs have the plain name), Pirambu, Senador Guiomard, Ulbra Ji-Paraná, Vitória-ES, SE Ypiranga |
| 2007 | November 2007 | 63 | 52 | Cristal, Holanda, Horizonte, Legião, Linense, Linhares FC, Luverdense, Petrolina, Salgueiro, Santa Cruz-RS, Toledo |
| 2008 | September 2008 | 63 | 62 | Linhares FC (it has Linhares EC) |
| 2018 | October 2018 | 20 | 19 | Atlético Acreano |
| 2023 | October 2023 | 20 | 19 | América-RN (no club of that name with its state) |
| 2009 to 2017, 2019 to 2022, 2024 to 2026 | the season's | 20 (2013: 21) | all | none |

The list of the real Série B 2009 named CRB in place of Ipatinga. CRB played the Série C of 2009 (both pages), so the row is now Ipatinga.

The counts are those of the name match outside the game. No game ran (L30).
