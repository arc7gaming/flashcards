#include "deck.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Deck createNewDeck() {

  Deck newDeck = malloc(sizeof(deck));
  newDeck->cards = malloc(sizeof(Card));
  newDeck->size = 0;

  return newDeck;
}

Card createNewCard(char *frontText, char *backText, size_t value) {
  Card newCard = malloc(sizeof(card));

  newCard->front = frontText;
  newCard->back = backText;
  newCard->index = 0;
  newCard->value = value;

  return newCard;
}

size_t parentIndex(size_t i) { return ((i + 1) / 2) - 1; }

size_t leftIndex(size_t i) { return (2 * (i + 1)) - 1; }

size_t rightIndex(size_t i) { return ((2 * (i + 1)) + 1) - 1; }

bool isEmpty(Deck deck) { return deck->size == 0; }

Card getMax(Deck deck) {
  if (deck->size < 1) {
    perror("heap underflow");
    return NULL;
  }

  return deck->cards[0];
}

void swapCards(Card *a, Card *b) {
  size_t a_index = (*a)->index;
  size_t b_index = (*b)->index;
  Card temp = *a;
  *a = *b;
  *b = temp;
  (*a)->index = a_index;
  (*b)->index = b_index;
}

void maxHeapify(Deck deck, size_t i) {
  size_t l_index = leftIndex(i);
  size_t r_index = rightIndex(i);

  size_t largest = 0;

  // BUG l and r are null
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

void increaseKey(Deck deck, Card card, size_t newValue) {
  if (newValue < card->value) {
    perror("New key is smaller than old key");
    return;
  }

  card->value = newValue;
  size_t i = card->index;

  while (i > 0 && deck->cards[parentIndex(i)]->value < deck->cards[i]->value) {
    swapCards(&deck->cards[i], &deck->cards[parentIndex(i)]);
    i = parentIndex(i);
  }
}

void enq(Deck deck, Card card) {
  deck->size++;
  deck->cards = realloc(deck->cards, sizeof(Card) * deck->size);

  size_t newValue = card->value;

  card->value = 0;
  deck->cards[deck->size - 1] = card;
  card->index = deck->size - 1;

  increaseKey(deck, card, newValue);
}

Card deq(Deck deck) {
  Card max = createNewCard(getMax(deck)->front, getMax(deck)->back,
                           getMax(deck)->value);

  swapCards(&deck->cards[0], &deck->cards[deck->size - 1]);
  free(deck->cards[deck->size - 1]);
  deck->size--;

  maxHeapify(deck, 0);

  return max;
}

void destroyCard(Card card) {
  free(card->front);
  free(card->back);
  free(card);
}

void destroyDeck(Deck deck) {
  for (size_t i = 0; i < deck->size; i++) {
    destroyCard(deck->cards[i]);
  }

  free(deck->cards);

  free(deck);
}

#ifdef TEST

int main() {
  Deck deck = createNewDeck();
  Card a = createNewCard("Front 1", "Back 1", 2);
  Card b = createNewCard("Front 2", "Back 2", 1);
  Card c = createNewCard("Front 3", "Back 3", 3);

  swapCards(&a, &b);

  assert(a->value == 1);
  assert(b->value == 2);

  swapCards(&a, &b);

  enq(deck, a);
  enq(deck, b);
  enq(deck, c);

  assert(deck->size == 3);

  Card top = deq(deck);

  assert(deck->size == 2);

  assert(top->index == 0);
  assert(top->value == 3);

  top = deq(deck);

  assert(deck->size == 1);

  assert(top->index == 0);
  assert(top->value == 2);

  top = deq(deck);

  assert(deck->size == 0);

  assert(top->index == 0);
  assert(top->value == 1);

  destroyDeck(deck);

  return 0;
}

#endif
