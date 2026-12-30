#include "deck.h"
#include <assert.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Deck *createNewDeck() {

  Deck *newDeck = malloc(sizeof(Deck));
  if (newDeck == nullptr) {
    exit(EXIT_FAILURE);
  }
  newDeck->cards = malloc(sizeof(Card *));
  if (newDeck->cards == nullptr) {
    exit(EXIT_FAILURE);
  }
  newDeck->size = 0;

  return newDeck;
}

Card *createNewCard(char *frontText, char *backText, double value) {
  Card *newCard = malloc(sizeof(Card));
  if (newCard == nullptr) {
    exit(EXIT_FAILURE);
  }

  newCard->front = frontText;
  newCard->back = backText;
  newCard->index = 0;
  newCard->value = value;

  return newCard;
}

bool isEmpty(Deck *deck) { return deck->size == 0; }

Card *getMax(Deck *deck) {
  if (deck->size < 1) {
    perror("heap underflow");
    exit(EXIT_FAILURE);
  }

  return deck->cards[0];
}

void swapCards(Card **a, Card **b) {
  size_t a_index = (*a)->index;
  size_t b_index = (*b)->index;
  Card *temp = *a;
  *a = *b;
  *b = temp;
  (*a)->index = a_index;
  (*b)->index = b_index;
}

void maxHeapify(Deck *deck, size_t i) {
  size_t l_index = LEFT(i);
  size_t r_index = RIGHT(i);

  size_t largest = 0;

  if (l_index < deck->size &&
      deck->cards[l_index]->value > deck->cards[i]->value) {
    largest = l_index;
  } else {
    largest = i;
  }
  if (r_index < deck->size &&
      deck->cards[r_index]->value > deck->cards[largest]->value) {
    largest = r_index;
  }
  if (largest != i) {
    swapCards(&deck->cards[i], &deck->cards[largest]);
    maxHeapify(deck, largest);
  }
}

void increaseKey(Deck *deck, Card *card, double newValue) {
  if (newValue < card->value) {
    perror("New key is smaller than old key");
    exit(EXIT_FAILURE);
  }

  card->value = newValue;
  size_t i = card->index;

  while (i > 0 && deck->cards[PARENT(i)]->value < deck->cards[i]->value) {
    swapCards(&deck->cards[i], &deck->cards[PARENT(i)]);
    i = PARENT(i);
  }
}

void enq(Deck *deck, Card *card) {
  deck->size++;
  deck->cards = realloc(deck->cards, sizeof(Card *) * deck->size);
  if (deck->cards == nullptr) {
    exit(EXIT_FAILURE);
  }

  double newValue = card->value;
  card->value = DBL_MIN;
  deck->cards[deck->size - 1] = card;
  card->index = deck->size - 1;

  increaseKey(deck, card, newValue);
}

Card *deq(Deck *deck) {
  Card *max = createNewCard(getMax(deck)->front, getMax(deck)->back,
                            getMax(deck)->value);

  swapCards(&deck->cards[0], &deck->cards[deck->size - 1]);
  free(deck->cards[deck->size - 1]);
  deck->size--;

  maxHeapify(deck, 0);

  return max;
}

void destroyCard(Card *card) {
  free(card->front);
  free(card->back);
  free(card);
}

void destroyDeck(Deck *deck) {
  for (size_t i = 0; i < deck->size; i++) {
    destroyCard(deck->cards[i]);
  }

  free(deck->cards);

  free(deck);
}

#ifdef TEST

int main() {
  Deck *deck = createNewDeck();
  Card *a = createNewCard("Front 1", "Back 1", 2);
  Card *b = createNewCard("Front 2", "Back 2", 1);
  Card *c = createNewCard("Front 3", "Back 3", 3);

  swapCards(&a, &b);

  assert(a->value == 1);
  assert(b->value == 2);

  swapCards(&a, &b);

  enq(deck, a);
  enq(deck, b);
  enq(deck, c);

  assert(deck->size == 3);

  Card *card = deq(deck);

  assert(deck->size == 2);

  assert(card->index == 0);
  assert(card->value == 3);

  card = deq(deck);

  assert(deck->size == 1);

  assert(card->index == 0);
  assert(card->value == 2);

  card = deq(deck);

  assert(deck->size == 0);

  assert(card->index == 0);
  assert(card->value == 1);

  destroyDeck(deck);
}

#endif
