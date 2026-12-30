#ifndef DECK_H
#define DECK_H

#include <stdbool.h>
#include <stddef.h>

#define PARENT(i) (((i + 1) / 2) - 1)
#define LEFT(i) ((2 * (i + 1)) - 1)
#define RIGHT(i) ((((2 * (i + 1)) + 1) - 1))

typedef struct card *Card;

typedef struct card {
  size_t index;
  double value;
  char *front;
  char *back;
} card;

typedef struct deck *Deck;

typedef struct deck {
  Card *cards;
  size_t size;
} deck;

Deck createNewDeck();

Card createNewCard(char *frontText, char *backText, double value);

size_t parentIndex(size_t i);

size_t leftIndex(size_t i);

size_t rightIndex(size_t i);

bool isEmpty(Deck deck);

Card getMax(Deck deck);

void swapCards(Card *a, Card *b);

void maxHeapify(Deck deck, size_t i);

void increaseKey(Deck deck, Card card, double newValue);

void enq(Deck deck, Card card);

Card deq(Deck deck);

void destroyCard(Card card);

void destroyDeck(Deck deck);

#endif
