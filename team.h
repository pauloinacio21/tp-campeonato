// TAD Team: um time do campeonato, com identificação e estatísticas acumuladas.
// Saldo de gols e pontos não ficam guardados: são calculados na hora a partir
// das outras estatísticas, assim nunca ficam desatualizados.

#ifndef TEAM_H
#define TEAM_H

typedef struct team Team;

// Cria um time com o id e o nome dados e todas as estatísticas zeradas.
// Devolve NULL se faltar memória. Quem guarda o time é responsável por liberá-lo.
Team *team_create(int id, const char *name);

// Acesso aos campos (o resto do programa não enxerga a struct).
int team_id(const Team *t);
const char *team_name(const Team *t);
int team_wins(const Team *t);
int team_draws(const Team *t);
int team_losses(const Team *t);
int team_goals_scored(const Team *t);
int team_goals_conceded(const Team *t);

// Valores calculados: saldo = GM - GS e pontos = 3V + E.
int team_goal_diff(const Team *t);
int team_points(const Team *t);

// Registra o resultado de uma partida do ponto de vista de t:
// soma os gols e conta vitória, empate ou derrota.
void team_register_match(Team *t, int goals_for, int goals_against);

// Compara dois times pelos critérios da classificação (PG, V, S, GM e menor ID).
// Devolve um número negativo se a deve ficar à frente de b, positivo se b fica
// à frente de a. Como o ID é único, nunca dá empate entre times diferentes.
int team_compare(const Team *a, const Team *b);

void team_free(Team *t);

#endif
