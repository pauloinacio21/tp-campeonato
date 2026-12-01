CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SRCS = main.c campeonato.c team.c teamlist.c match.c matchlist.c
OBJS = $(SRCS:.c=.o)
TARGET = campeonato

.PHONY: all compile run clean

# "make" compila e executa
all: compile run

compile: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# dependências dos headers, para recompilar quando um .h mudar
main.o: main.c campeonato.h teamlist.h matchlist.h team.h match.h
campeonato.o: campeonato.c campeonato.h teamlist.h matchlist.h team.h match.h
team.o: team.c team.h
teamlist.o: teamlist.c teamlist.h team.h
match.o: match.c match.h
matchlist.o: matchlist.c matchlist.h match.h

clean:
	rm -f $(OBJS) $(TARGET) classificacao.csv
