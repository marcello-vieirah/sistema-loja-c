CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude

OBJS = build/main.o build/produto.o build/arquivo.o

all: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o sistema

build/main.o: src/main.c include/produto.h include/arquivo.h
	mkdir -p build
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o

build/produto.o: src/produto.c include/produto.h
	mkdir -p build
	$(CC) $(CFLAGS) -c src/produto.c -o build/produto.o

build/arquivo.o: src/arquivo.c include/arquivo.h include/produto.h
	mkdir -p build
	$(CC) $(CFLAGS) -c src/arquivo.c -o build/arquivo.o

run: all
	./sistema

clean:
	rm -rf build sistema