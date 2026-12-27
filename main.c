#include "srs.h"
#include <stdio.h>

int main(int argc, char **argv) {

  Deck deck = createNewDeck();
  readFile(deck);

  for (;;) {
    printf("1. Open deck\n2. Add card\n3. Quit\n> ");

    int choice;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)) {
      if (sscanf(buffer, "%d", &choice) == 1) {
        break;
      } else {
        printf("Invalid input\n> ");
      }
    }

    if (choice == 1) {
      openDeck(deck);
    } else if (choice == 2) {
      addCard(deck);
    } else {
      emptyQueue(deck);
      return 0;
    }
  }

  return 0;
}
