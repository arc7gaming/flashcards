CC = clang

CFLAGS = -Wall -Wextra -std=c23

bin/flashcards: bin/main.o bin/srs.o bin/deck.o
	$(CC) $(CFLAGS) -o bin/flashcards bin/main.o bin/srs.o bin/deck.o

bin/debug: bin/debugmain.o bin/debugsrs.o bin/debugdeck.o
	$(CC) $(CFLAGS) -g -O0 -o bin/debug bin/debugmain.o bin/debugsrs.o bin/debugdeck.o

bin/main.o: srs.h
	mkdir -p bin
	$(CC) $(CFLAGS) -c main.c -o bin/main.o

bin/srs.o: srs.h 
	mkdir -p bin
	$(CC) $(CFLAGS) -c srs.c -o bin/srs.o

bin/deck.o: deck.h
	mkdir -p bin
	$(CC) $(CFLAGS) -c deck.c -o bin/deck.o

bin/debugmain.o: srs.h
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 -c main.c -o bin/debugmain.o

bin/debugsrs.o: srs.h
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 -c srs.c -o bin/debugsrs.o

bin/debugdeck.o: deck.h
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 -c deck.c -o bin/debugdeck.o

testdeck: deck.h
	mkdir -p bin
	$(CC) $(CFLAGS) -g -O0 deck.c -o bin/deck.o -DTEST

clean:
	rm -rf bin
	rm -f cards.txt
