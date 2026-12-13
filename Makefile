CC = gcc
CFLAGS = -Wall -Iinclude

all:
	$(CC) $(CFLAGS) src/main.c src/parser.c src/simulador.c src/relatorio.c -o simulador

clean:
	rm -f simulador simulador.exe