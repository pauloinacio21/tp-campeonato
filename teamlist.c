#include "teamlist.h"
#include <stdlib.h>

typedef struct tl_node {
    Team *team;
    struct tl_node *next;
    struct tl_node *prev;
} TLNode;

struct teamlist {
    TLNode *first;
    TLNode *last;
    int n;
};

TeamList *tl_create(void) {
    TeamList *tl = (TeamList *) malloc(sizeof(TeamList));
    if (tl == NULL)
        return NULL;

    tl->first = NULL;
    tl->last = NULL;
    tl->n = 0;
    return tl;
}

// cria um nó solto, ainda sem ligação com a lista
static TLNode *new_node(Team *t) {
    TLNode *node = (TLNode *) malloc(sizeof(TLNode));
    if (node == NULL)
        return NULL;
    node->team = t;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

void tl_append(TeamList *tl, Team *t) {
    TLNode *node = new_node(t);
    if (node == NULL)
        return;

    node->prev = tl->last;
    if (tl->last == NULL)        // lista vazia: o novo é o primeiro também
        tl->first = node;
    else
        tl->last->next = node;

    tl->last = node;
    tl->n++;
}

void tl_insert_sorted(TeamList *tl, Team *t) {
    TLNode *node = new_node(t);
    if (node == NULL)
        return;

    // anda até achar o primeiro time que deve ficar atrás do novo
    TLNode *p = tl->first;
    while (p != NULL && team_compare(p->team, t) < 0)
        p = p->next;

    if (p == NULL) {
        // ninguém fica atrás dele: entra no fim (cobre também a lista vazia)
        node->prev = tl->last;
        if (tl->last == NULL)
            tl->first = node;
        else
            tl->last->next = node;
        tl->last = node;
    } else {
        // entra logo antes de p
        node->next = p;
        node->prev = p->prev;
        if (p->prev == NULL)     // p era o primeiro
            tl->first = node;
        else
            p->prev->next = node;
        p->prev = node;
    }
    tl->n++;
}

int tl_size(const TeamList *tl) {
    return tl->n;
}

Team *tl_get(const TeamList *tl, int i) {
    TLNode *p = tl->first;
    for (int k = 0; k < i; k++)
        p = p->next;
    return p->team;
}

Team *tl_find_by_id(const TeamList *tl, int id) {
    for (TLNode *p = tl->first; p != NULL; p = p->next) {
        if (team_id(p->team) == id)
            return p->team;
    }
    return NULL;
}

void tl_free(TeamList *tl) {
    TLNode *p = tl->first;
    while (p != NULL) {
        TLNode *next = p->next;  // guarda antes de liberar o nó atual
        team_free(p->team);
        free(p);
        p = next;
    }
    free(tl);
}

void tl_free_nodes(TeamList *tl) {
    TLNode *p = tl->first;
    while (p != NULL) {
        TLNode *next = p->next;
        free(p);
        p = next;
    }
    free(tl);
}
