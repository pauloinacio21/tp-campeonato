#include "campeonato.h"
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 256

// tira o '\n' (e o '\r', caso o arquivo tenha sido salvo no Windows) do fim da linha
static void strip_newline(char *line) {
    line[strcspn(line, "\r\n")] = '\0';
}

TeamList *load_teams(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir %s\n", filename);
        return NULL;
    }

    TeamList *teams = tl_create();
    char line[LINE_SIZE];

    // descarta o cabeçalho "ID,Nome"; se nem ele existir, o arquivo está vazio
    if (fgets(line, LINE_SIZE, f) == NULL) {
        fclose(f);
        return teams;
    }

    while (fgets(line, LINE_SIZE, f) != NULL) {
        strip_newline(line);
        int id;
        char name[50];
        // %49[^\n] lê o nome até o fim da linha, no máximo 49 letras + o '\0'
        if (sscanf(line, "%d,%49[^\n]", &id, name) == 2)
            tl_append(teams, team_create(id, name));
    }

    fclose(f);
    return teams;
}

MatchList *load_matches(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir %s\n", filename);
        return NULL;
    }

    MatchList *matches = ml_create();
    char line[LINE_SIZE];

    // descarta o cabeçalho; arquivo totalmente vazio = nenhuma partida
    if (fgets(line, LINE_SIZE, f) == NULL) {
        fclose(f);
        return matches;
    }

    while (fgets(line, LINE_SIZE, f) != NULL) {
        int id, t1, t2, g1, g2;
        // linhas que não tenham os 5 números (ex.: linha em branco) são ignoradas
        if (sscanf(line, "%d,%d,%d,%d,%d", &id, &t1, &t2, &g1, &g2) == 5)
            ml_append(matches, match_create(id, t1, t2, g1, g2));
    }

    fclose(f);
    return matches;
}

void apply_matches(TeamList *teams, const MatchList *matches) {
    for (int i = 0; i < ml_size(matches); i++) {
        Match *m = ml_get(matches, i);
        Team *t1 = tl_find_by_id(teams, match_team1(m));
        Team *t2 = tl_find_by_id(teams, match_team2(m));

        if (t1 == NULL || t2 == NULL) {
            fprintf(stderr, "Aviso: partida %d tem time inexistente, ignorada\n",
                    match_id(m));
            continue;
        }

        // cada time registra a partida do seu ponto de vista:
        // os gols dele como marcados e os do adversário como sofridos
        team_register_match(t1, match_goals1(m), match_goals2(m));
        team_register_match(t2, match_goals2(m), match_goals1(m));
    }
}

TeamList *build_standings(const TeamList *teams) {
    // em vez de um algoritmo de ordenação à parte, cada time é inserido
    // direto na posição certa de uma lista nova (inserção ordenada)
    TeamList *standings = tl_create();
    for (int i = 0; i < tl_size(teams); i++)
        tl_insert_sorted(standings, tl_get(teams, i));
    return standings;
}

// %-19s conta bytes, não letras. Letras acentuadas em UTF-8 ocupam 2 bytes,
// e o segundo byte sempre tem o formato 10xxxxxx. Contando esses bytes extras,
// dá pra completar com espaços e manter a coluna alinhada.
static int utf8_extra_bytes(const char *s) {
    int n = 0;
    for (const unsigned char *p = (const unsigned char *) s; *p != '\0'; p++) {
        if ((*p & 0xC0) == 0x80)
            n++;
    }
    return n;
}

void print_standings(const TeamList *standings) {
    printf("%-4s%-5s%-19s%-5s%-5s%-5s%-5s%-5s%-5s%s\n",
           "Pos", "ID", "Time", "V", "E", "D", "GM", "GS", "S", "PG");

    for (int i = 0; i < tl_size(standings); i++) {
        Team *t = tl_get(standings, i);

        printf("%-4d%-5d%-19s", i + 1, team_id(t), team_name(t));
        for (int k = 0; k < utf8_extra_bytes(team_name(t)); k++)
            putchar(' ');

        printf("%-5d%-5d%-5d%-5d%-5d%-5d%d\n",
               team_wins(t), team_draws(t), team_losses(t),
               team_goals_scored(t), team_goals_conceded(t),
               team_goal_diff(t), team_points(t));
    }
}

void print_summary(const TeamList *standings, const TeamList *teams,
                   const MatchList *matches) {
    int n_teams = tl_size(teams);
    int total = n_teams * (n_teams - 1) / 2;   // turno único: todos contra todos
    int played = ml_size(matches);

    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", played, total);

    if (played == 0) {
        printf("Nenhuma partida foi disputada ainda.\n");
        return;
    }

    // a lista já está na ordem da classificação, então o primeiro é o líder
    Team *leader = tl_get(standings, 0);
    printf("%s: %s (%d pontos)\n", played == total ? "Campeão" : "Líder",
           team_name(leader), team_points(leader));

    // melhor ataque e melhor defesa: percorro na ordem da classificação e só
    // troco quando aparece alguém estritamente melhor. Assim, no empate, fica
    // o time mais bem classificado, como pede o enunciado.
    Team *best_attack = leader;
    Team *best_defense = leader;
    for (int i = 1; i < tl_size(standings); i++) {
        Team *t = tl_get(standings, i);
        if (team_goals_scored(t) > team_goals_scored(best_attack))
            best_attack = t;
        if (team_goals_conceded(t) < team_goals_conceded(best_defense))
            best_defense = t;
    }
    printf("Melhor ataque: %s (%d gols marcados)\n",
           team_name(best_attack), team_goals_scored(best_attack));
    printf("Melhor defesa: %s (%d gols sofridos)\n",
           team_name(best_defense), team_goals_conceded(best_defense));

    // maior goleada: mesma ideia, na ordem do arquivo. Com o '>' estrito,
    // no empate fica a primeira partida que apareceu.
    Match *biggest = ml_get(matches, 0);
    for (int i = 1; i < played; i++) {
        Match *m = ml_get(matches, i);
        if (match_goal_margin(m) > match_goal_margin(biggest))
            biggest = m;
    }
    Team *home = tl_find_by_id(teams, match_team1(biggest));
    Team *away = tl_find_by_id(teams, match_team2(biggest));
    printf("Maior goleada: %s %d x %d %s\n",
           home != NULL ? team_name(home) : "?", match_goals1(biggest),
           match_goals2(biggest), away != NULL ? team_name(away) : "?");
}

int save_standings_csv(const TeamList *standings, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        fprintf(stderr, "Erro: não foi possível criar %s\n", filename);
        return 0;
    }

    fprintf(f, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");
    for (int i = 0; i < tl_size(standings); i++) {
        Team *t = tl_get(standings, i);
        fprintf(f, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                i + 1, team_id(t), team_name(t),
                team_wins(t), team_draws(t), team_losses(t),
                team_goals_scored(t), team_goals_conceded(t),
                team_goal_diff(t), team_points(t));
    }

    fclose(f);
    return 1;
}
