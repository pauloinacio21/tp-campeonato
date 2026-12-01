// TAD Match: uma partida já disputada, com os mesmos campos de partidas.csv.

#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

// Cria uma partida. Devolve NULL se faltar memória.
Match *match_create(int id, int team1, int team2, int goals1, int goals2);

int match_id(const Match *m);
int match_team1(const Match *m);
int match_team2(const Match *m);
int match_goals1(const Match *m);
int match_goals2(const Match *m);

// Diferença de gols da partida, sempre positiva (usada para achar a maior goleada).
int match_goal_margin(const Match *m);

void match_free(Match *m);

#endif
