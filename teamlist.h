// TAD TeamList: coleção de times numa lista duplamente encadeada.
// Os nós guardam ponteiros para os times (não cópias), então dois TeamList
// podem apontar para os mesmos times. Por isso existem duas formas de liberar.

#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"

typedef struct teamlist TeamList;

// Cria uma lista vazia. Devolve NULL se faltar memória.
TeamList *tl_create(void);

// Insere t no fim da lista, em tempo constante (a lista guarda o último nó).
void tl_append(TeamList *tl, Team *t);

// Insere t na posição certa de acordo com team_compare, mantendo a lista
// ordenada pela classificação.
void tl_insert_sorted(TeamList *tl, Team *t);

int tl_size(const TeamList *tl);

// Devolve o time da posição i (começando em 0). Precisa andar pelos nós
// desde o início, então custa O(i). Requer 0 <= i < tl_size(tl).
Team *tl_get(const TeamList *tl, int i);

// Procura o time com o ID dado. Devolve NULL se não existir.
Team *tl_find_by_id(const TeamList *tl, int id);

// Libera os nós da lista E os times guardados nela.
void tl_free(TeamList *tl);

// Libera só os nós da lista, sem tocar nos times. Usada quando outra lista
// é a dona dos times (como a lista da classificação, que reaproveita os
// ponteiros da lista original).
void tl_free_nodes(TeamList *tl);

#endif
