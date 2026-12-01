// TAD MatchList: coleção de partidas numa lista simplesmente encadeada,
// na mesma ordem em que foram lidas do arquivo.

#ifndef MATCHLIST_H
#define MATCHLIST_H

#include "match.h"

typedef struct matchlist MatchList;

// Cria uma lista vazia. Devolve NULL se faltar memória.
MatchList *ml_create(void);

// Insere m no fim da lista. A lista passa a ser dona de m.
void ml_append(MatchList *ml, Match *m);

int ml_size(const MatchList *ml);

// Devolve a partida da posição i (começando em 0), em O(i).
// Requer 0 <= i < ml_size(ml).
Match *ml_get(const MatchList *ml, int i);

// Libera os nós e as partidas guardadas.
void ml_free(MatchList *ml);

#endif
