CC = clang

CFLAGS = -Wall -Werror -std=c23

bin/flashcards: bin/srs.o bin/deck.o
	$(CC) $(CFLAGS) -o bin/flashcards bin/srs.o bin/deck.o

bin/srs.o: srs.c deck.h 
	mkdir -p bin
	$(CC) $(CFLAGS) -c srs.c -o bin/srs.o

bin/deck.o: deck.c
	mkdir -p bin
	$(CC) $(CFLAGS) -c deck.c -o bin/deck.o

testdeck: deck.c
	mkdir -p bin
	$(CC) $(CFLAGS) deck.c -o bin/deck.o -DTEST

clean:
	rm -rf bin
	rm -f cards.txt
