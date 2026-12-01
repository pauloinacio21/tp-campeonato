// Etapas do programa: carga, apuração, classificação e relatório.
// Junta os TADs Team, TeamList, Match e MatchList sem conhecer a estrutura deles.

#ifndef CAMPEONATO_H
#define CAMPEONATO_H

#include "teamlist.h"
#include "matchlist.h"

// Carga: lê os arquivos CSV (ignorando o cabeçalho) e devolve as coleções.
// Devolvem NULL se o arquivo não puder ser aberto.
TeamList *load_teams(const char *filename);
MatchList *load_matches(const char *filename);

// Apuração: aplica o resultado de cada partida nos dois times envolvidos.
void apply_matches(TeamList *teams, const MatchList *matches);

// Classificação: devolve uma nova lista, ordenada pelos critérios de desempate,
// que aponta para os MESMOS times de teams. Libere com tl_free_nodes.
TeamList *build_standings(const TeamList *teams);

// Relatório: tabela na tela, resumo do campeonato e gravação do CSV.
void print_standings(const TeamList *standings);
void print_summary(const TeamList *standings, const TeamList *teams,
                   const MatchList *matches);
int save_standings_csv(const TeamList *standings, const char *filename);

#endif
