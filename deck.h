#ifndef DECK_H
#define DECK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct card *Card;

typedef struct card {
  size_t index;
  size_t value;
  char *front;
  char *back;
} card;

typedef struct deck *Deck;

typedef struct deck {
  Card *cards;
  size_t size;
} deck;

Deck createNewDeck();

Card createNewCard(char *frontText, char *backText, size_t value);

size_t parentIndex(size_t i);

size_t leftIndex(size_t i);

size_t rightIndex(size_t i);

bool isEmpty(Deck deck);

Card getMax(Deck deck);

void swapCards(Card *a, Card *b);

void maxHeapify(Deck deck, size_t i);

void increaseKey(Deck deck, Card card, size_t newValue);

void enq(Deck deck, Card card);

Card deq(Deck deck);

void destroyCard(Card card);

void destroyDeck(Deck deck);

#endif
