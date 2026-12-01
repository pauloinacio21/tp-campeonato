#include "team.h"
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 50

struct team {
    int id;
    char name[NAME_SIZE];
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = (Team *) malloc(sizeof(Team));
    if (t == NULL)
        return NULL;

    t->id = id;
    // strncpy não garante o '\0' se o nome for grande, então fecho na mão
    strncpy(t->name, name, NAME_SIZE - 1);
    t->name[NAME_SIZE - 1] = '\0';

    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;
    return t;
}

int team_id(const Team *t) { return t->id; }
const char *team_name(const Team *t) { return t->name; }
int team_wins(const Team *t) { return t->wins; }
int team_draws(const Team *t) { return t->draws; }
int team_losses(const Team *t) { return t->losses; }
int team_goals_scored(const Team *t) { return t->goals_scored; }
int team_goals_conceded(const Team *t) { return t->goals_conceded; }

int team_goal_diff(const Team *t) {
    return t->goals_scored - t->goals_conceded;
}

int team_points(const Team *t) {
    return 3 * t->wins + t->draws;
}

void team_register_match(Team *t, int goals_for, int goals_against) {
    t->goals_scored += goals_for;
    t->goals_conceded += goals_against;

    if (goals_for > goals_against)
        t->wins++;
    else if (goals_for == goals_against)
        t->draws++;
    else
        t->losses++;
}

int team_compare(const Team *a, const Team *b) {
    // cada critério só é olhado se os anteriores empataram.
    // b - a dá negativo quando a tem mais, ou seja, quando a vem antes
    if (team_points(a) != team_points(b))
        return team_points(b) - team_points(a);
    if (a->wins != b->wins)
        return b->wins - a->wins;
    if (team_goal_diff(a) != team_goal_diff(b))
        return team_goal_diff(b) - team_goal_diff(a);
    if (a->goals_scored != b->goals_scored)
        return b->goals_scored - a->goals_scored;
    // no último critério é o menor ID que vem antes, por isso inverte
    return a->id - b->id;
}

void team_free(Team *t) {
    free(t);
}
