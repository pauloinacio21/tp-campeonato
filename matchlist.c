#include "matchlist.h"
#include <stdlib.h>

// as partidas só são percorridas do início pro fim, então basta o next
typedef struct ml_node {
    Match *match;
    struct ml_node *next;
} MLNode;

struct matchlist {
    MLNode *first;
    MLNode *last;   // guardar o último deixa o append direto, sem percorrer
    int n;
};

MatchList *ml_create(void) {
    MatchList *ml = (MatchList *) malloc(sizeof(MatchList));
    if (ml == NULL)
        return NULL;

    ml->first = NULL;
    ml->last = NULL;
    ml->n = 0;
    return ml;
}

void ml_append(MatchList *ml, Match *m) {
    MLNode *node = (MLNode *) malloc(sizeof(MLNode));
    if (node == NULL)
        return;

    node->match = m;
    node->next = NULL;

    if (ml->last == NULL)
        ml->first = node;
    else
        ml->last->next = node;
    ml->last = node;
    ml->n++;
}

int ml_size(const MatchList *ml) {
    return ml->n;
}

Match *ml_get(const MatchList *ml, int i) {
    MLNode *p = ml->first;
    for (int k = 0; k < i; k++)
        p = p->next;
    return p->match;
}

void ml_free(MatchList *ml) {
    MLNode *p = ml->first;
    while (p != NULL) {
        MLNode *next = p->next;
        match_free(p->match);
        free(p);
        p = next;
    }
    free(ml);
}
