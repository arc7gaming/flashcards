#include "srs.h"
#include "deck.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void readFile(Deck *deck) {
  FILE *fp = fopen("cards.txt", "r");
  if (fp == nullptr) {
    return;
  }
  char line[1024];

  size_t i = 0;
  char *front = "";
  char *back = "";

  while (fgets(line, sizeof(line), fp)) {
    if (i == 0) {
      front = strdup(line);
      if (front == nullptr) {
        exit(EXIT_FAILURE);
      }
      i++;
    } else if (i == 1) {
      back = strdup(line);
      if (back == nullptr) {
        exit(EXIT_FAILURE);
      }
      i = 0;
      Card *newCard = createNewCard(front, back, 1);
      enq(deck, newCard);
    }
  }
  fclose(fp);
}

void runCards(Deck *deck) {

  printf("Enter q to quit");

  for (;;) {
    Card *current_card = deq(deck);

    printf("\n%s\n", current_card->front);

    printf("Enter to see back: ");

    getc(stdin);

    printf("\n%s\n", current_card->back);

    printf("Enter pass/fail(1/2): ");

    size_t x = 0;

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)) {
      if (sscanf(buffer, "%zu", &x) == 1) {
        if (x >= 2) { // fail
          current_card->value *= 2;
        } else { // pass
          current_card->value = (current_card->value) / 2;
        }
        Card *newCard = createNewCard(current_card->front, current_card->back,
                                      current_card->value);
        enq(deck, newCard);
#ifdef DEBUG
        for (size_t i = 0; i < deck->size; i++) {
          printf("\nindex: %zu\n", deck->cards[i]->index);
          printf("front: %s", deck->cards[i]->front);
          printf("back: %s", deck->cards[i]->back);
          printf("\nvalue: %.2g\n", deck->cards[i]->value);
        }
#endif
        break;
      } else {
        Card *newCard = createNewCard(current_card->front, current_card->back,
                                      current_card->value);
        enq(deck, newCard);
#ifdef DEBUG
        for (size_t i = 0; i < deck->size; i++) {
          printf("\nindex: %zu\n", deck->cards[i]->index);
          printf("front: %s", deck->cards[i]->front);
          printf("back: %s", deck->cards[i]->back);
          printf("\nvalue: %.2g\n", deck->cards[i]->value);
        }
#endif
        return;
      }
    }
  }
}

void openDeck(Deck *deck) {
  if (!isEmpty(deck))
    runCards(deck);
  else {
    printf("This deck is empty\n");
  }
}

void addCard(Deck *deck) {
  FILE *fp = fopen("cards.txt", "a");
  if (fp == nullptr) {
    exit(EXIT_FAILURE);
  }

  printf("Enter front: ");

  char front[1024];
  char back[1024];

  fgets(front, sizeof(front), stdin);

  printf("Enter back: ");

  fgets(back, sizeof(back), stdin);

  fprintf(fp, "%s", front);
  fprintf(fp, "%s", back);

  char *front_copy = strdup(front);
  if (front_copy == nullptr) {
    exit(EXIT_FAILURE);
  }
  char *back_copy = strdup(back);
  if (back_copy == nullptr) {
    exit(EXIT_FAILURE);
  }
  Card *newCard = createNewCard(front_copy, back_copy, 1);
  enq(deck, newCard);

  fclose(fp);
}

void emptyQueue(Deck *deck) {
  FILE *fp = fopen("cards_temp.txt", "w");
  if (fp == nullptr) {
    exit(EXIT_FAILURE);
  }

  while (!isEmpty(deck)) {
    Card *card = deq(deck);
    fprintf(fp, "%s", card->front);
    fprintf(fp, "%s", card->back);
  }

  destroyDeck(deck);

  fclose(fp);

  remove("cards.txt");
  rename("cards_temp.txt", "cards.txt");
}
