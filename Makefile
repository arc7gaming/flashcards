CC = clang

CFLAGS = -Wall -Werror -std=c23

bin/flashcards: bin/srs.o bin/deck.o
	$(CC) $(CFLAGS) -o bin/flashcards bin/srs.o bin/deck.o

bin/debug: bin/debugsrs.o bin/debugdeck.o
	$(CC) $(CFLAGS) -g -O0 -o bin/debug bin/debugsrs.o bin/debugdeck.o

bin/srs.o: srs.c deck.h 
	mkdir -p bin
	$(CC) $(CFLAGS) -c srs.c -o bin/srs.o

bin/deck.o: deck.c
	mkdir -p bin
	$(CC) $(CFLAGS) -c deck.c -o bin/deck.o

bin/debugsrs.o: srs.c deck.h 
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 -c srs.c -o bin/debugsrs.o

bin/debugdeck.o: deck.c
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 -c deck.c -o bin/debugdeck.o

testdeck: deck.c
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 deck.c -o bin/deck.o -DTEST

clean:
	rm -rf bin
	rm -f cards.txt
