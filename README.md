# Fechando o Campeonato

Trabalho prático de Estrutura de Dados, IFES Campus Serra, 2026-2.

**Aluno:** Paulo da Silva Inacio, matrícula 20201bsi0346

O programa lê os times e as partidas do Campeonato Computacional de Futebol a partir dos arquivos CSV, calcula as estatísticas de cada time, monta a tabela de classificação (com os desempates) e mostra um resumo do campeonato. A tabela também é salva em `classificacao.csv`.

## Como rodar

Precisa de `gcc` e `make`. Eu testei no Linux.

```bash
make            # compila e já roda
make compile    # só compila (gera o ./campeonato)
make run        # roda
make clean      # apaga os .o, o executável e o classificacao.csv
```

O programa sempre lê `times.csv` e `partidas.csv` da pasta onde está. Não tem menu, ele roda tudo de uma vez e termina.

### Testando os cenários

Deixei os três arquivos de partidas do professor no repositório. Pra testar um deles, é só copiar por cima do `partidas.csv`:

```bash
cp partidas_vazio.csv partidas.csv      # campeonato que ainda não começou
cp partidas_parcial.csv partidas.csv    # 20 de 45 partidas, mostra o líder
cp partidas_completo.csv partidas.csv   # todas as 45, mostra o campeão
make
```

O `partidas.csv` que está no repositório é o cenário completo.

### Saída do cenário completo

```
Pos ID   Time               V    E    D    GM   GS   S    PG
1   6    NETunos            5    2    2    21   9    12   17
2   7    LOOPardos          5    1    3    14   12   2    16
3   4    PYthons            4    3    2    13   9    4    15
4   1    ESCorpiões         4    3    2    14   19   -5   15
5   2    SemCTRL            3    3    3    15   13   2    12
6   5    SeQueLas           3    1    5    13   18   -5   10
7   9    REACTivos          2    4    3    14   12   2    10
8   8    RUSTicos           2    4    3    12   10   2    10
9   0    JAVAlis            2    4    3    15   21   -6   10
10  3    GOrilas            1    3    5    8    16   -8   6

===== Resumo do campeonato =====
Partidas disputadas: 45 de 45
Campeão: NETunos (17 pontos)
Melhor ataque: NETunos (21 gols marcados)
Melhor defesa: NETunos (9 gols sofridos)
Maior goleada: ESCorpiões 0 x 5 RUSTicos
```

## Arquivos

- `main.c`: só chama as etapas do programa, em ordem
- `campeonato.h/.c`: leitura dos arquivos, apuração, classificação e relatório
- `team.h/.c`: TAD Team
- `teamlist.h/.c`: TAD TeamList (lista duplamente encadeada)
- `match.h/.c`: TAD Match
- `matchlist.h/.c`: TAD MatchList (lista simplesmente encadeada)
- `Makefile`
- `times.csv`, `partidas.csv` e os três cenários de teste

## Como o programa funciona

O `main.c` faz quatro coisas, nessa ordem:

1. **Carga:** lê `times.csv` e `partidas.csv` (pulando o cabeçalho) e guarda tudo nas listas.
2. **Apuração:** passa por cada partida e atualiza os dois times que jogaram.
3. **Classificação:** monta uma lista nova com os times já na ordem da tabela.
4. **Relatório:** imprime a tabela e o resumo e grava o `classificacao.csv`.

## Os TADs

Em todos eles a struct fica escondida no `.c`, e o resto do programa só usa as funções do `.h`. Assim ninguém mexe nos campos direto.

- **Team:** id, nome, vitórias, empates, derrotas, gols marcados e gols sofridos. Tem as funções de acesso a cada campo, `team_register_match` (registra o resultado de uma partida), `team_goal_diff` e `team_points` (calculam saldo e pontos) e `team_compare` (compara dois times pelos critérios de desempate).
- **TeamList:** lista duplamente encadeada de times, guardando o primeiro nó, o último e a quantidade. Tem `tl_append`, `tl_insert_sorted`, `tl_get`, `tl_find_by_id` e duas funções de liberar (explico abaixo).
- **Match:** uma partida, com os mesmos campos do arquivo (id, os dois times e os gols de cada um).
- **MatchList:** lista simplesmente encadeada de partidas, na ordem do arquivo.

## Decisões que tomei

**Saldo e pontos não ficam guardados.** O time só guarda V, E, D, GM e GS. O saldo (GM − GS) e os pontos (3V + E) são calculados na hora em que alguém pede, então nunca ficam desatualizados.

**Cada time registra a partida do ponto de vista dele.** A função `team_register_match` recebe os gols a favor e contra e decide sozinha se foi vitória, empate ou derrota. Na apuração eu chamo ela duas vezes pra cada partida, uma pra cada time, invertendo os gols.

**Ordenação por inserção ordenada.** Segui a dica do enunciado e não usei um algoritmo de ordenação separado. Cada time entra direto na posição certa de uma lista nova (`tl_insert_sorted`). Quem decide a posição é a `team_compare`, que vai olhando os critérios na ordem (pontos, vitórias, saldo, gols marcados e menor ID) e só passa pro próximo quando o anterior empata. Como o ID não se repete, dois times nunca empatam em tudo. No cenário vazio todo mundo empata até o último critério, então a tabela sai na ordem dos IDs, como o enunciado pede.

**Duas listas com os mesmos times.** A lista da classificação não copia os times, ela aponta pros mesmos times da lista original. Por isso fiz duas formas de liberar:
- `tl_free` libera os nós e os times (uso na lista original);
- `tl_free_nodes` libera só os nós (uso na lista da classificação).

Assim cada time é liberado uma vez só, que era o cuidado que o enunciado pedia.

**Por que lista dupla pros times e simples pras partidas.** Nos times, guardar o último nó deixa o append direto, e o `prev` ajuda a encaixar um time no meio da lista na inserção ordenada. As partidas só são lidas do começo pro fim, então ali bastou o `next`.

**Achar o time pelo ID.** As partidas só têm o ID dos times, então a `tl_find_by_id` percorre a lista até achar. Com 10 times isso é rapidinho. Se aparecer uma partida com um ID que não existe, ela é ignorada e o programa avisa, em vez de travar.

**Desempates do resumo.** No melhor ataque e na melhor defesa eu percorro os times na ordem da classificação e só troco quando aparece alguém estritamente melhor, então no empate fica o mais bem classificado. Na maior goleada é a mesma coisa, só que na ordem do arquivo, então no empate fica a primeira partida. "Campeão" só aparece quando todas as partidas foram jogadas (com 10 times, 10 × 9 / 2 = 45); antes disso aparece "Líder".

**Alinhamento com acento.** O `%-19s` conta bytes e não letras, e o "õ" de ESCorpiões ocupa 2 bytes em UTF-8, o que desalinhava a coluna. Pra resolver, conto os bytes extras do nome (os que começam com `10` em binário) e imprimo um espaço a mais pra cada um.

**Leitura dos arquivos.** Leio linha por linha com `fgets` e separo os campos com `sscanf`. Também tiro o `\r` do fim da linha, caso o arquivo tenha sido salvo no Windows, e ignoro linhas incompletas.

## Testes

Rodei os três cenários. O completo bateu certinho com a saída do enunciado, inclusive nos desempates. O parcial eu conferi fazendo as contas por fora. No vazio a tabela sai zerada e o resumo avisa que nenhuma partida foi jogada. Também passei os três no `valgrind` e não ficou nenhuma memória sem liberar.
