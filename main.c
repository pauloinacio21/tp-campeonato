#include "campeonato.h"
#include <stdio.h>

int main(void) {
    // 1. carga
    TeamList *teams = load_teams("times.csv");
    if (teams == NULL)
        return 1;

    MatchList *matches = load_matches("partidas.csv");
    if (matches == NULL) {
        tl_free(teams);
        return 1;
    }

    // 2. apuração
    apply_matches(teams, matches);

    // 3. classificação
    TeamList *standings = build_standings(teams);

    // 4. relatório
    print_standings(standings);
    print_summary(standings, teams, matches);
    save_standings_csv(standings, "classificacao.csv");

    // a lista da classificação aponta para os mesmos times de teams,
    // então ela libera só os próprios nós; quem libera os times é teams
    tl_free_nodes(standings);
    tl_free(teams);
    ml_free(matches);
    return 0;
}
