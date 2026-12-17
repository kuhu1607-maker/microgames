#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void displayPiles(int piles[], int numPiles) {
    printf("\nCurrent piles:\n");
    for (int i = 0; i < numPiles; i++) {
        printf("Pile %d: %d ", i + 1, piles[i]);
        for (int j = 0; j < piles[i]; j++) {
            printf("* ");
        }
        printf("\n");
    }
    printf("\n");
}

int isGameOver(int piles[], int numPiles) {
    for (int i = 0; i < numPiles; i++) {
        if (piles[i] > 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int numPiles;
    int currentPlayer = 1;
    int chosenPile, removeCount;

    srand(time(NULL));

    printf("=== Welcome to the Nim Game (Misere Rule) ===\n");
    printf("Rules: Pick a pile and remove at least 1 stone.\n");
    printf("The player who takes the LAST stone LOSES!\n\n");

    printf("Enter the number of piles (1-10): ");
    while (scanf("%d", &numPiles) != 1 || numPiles < 1 || numPiles > 10) {
        printf("Invalid input. Enter a number between 1 and 10: ");
        while (getchar() != '\n');
    }

    int piles[10];
    for (int i = 0; i < numPiles; i++) {
        printf("Enter number of stones for Pile %d (at least 1): ", i + 1);
        while (scanf("%d", &piles[i]) != 1 || piles[i] < 1) {
            printf("Invalid input. Enter at least 1 stone: ");
            while (getchar() != '\n');
        }
    }

    while (!isGameOver(piles, numPiles)) {
        displayPiles(piles, numPiles);

        if (currentPlayer == 1) {
            printf("Your turn (Player 1):\n");
            printf("Choose a pile (1-%d): ", numPiles);
            if (scanf("%d", &chosenPile) != 1 || chosenPile < 1 || chosenPile > numPiles || piles[chosenPile - 1] == 0) {
                printf("Invalid pile choice. Try again.\n");
                while (getchar() != '\n');
                continue;
            }

            printf("How many stones to remove from Pile %d (1-%d): ", chosenPile, piles[chosenPile - 1]);
            if (scanf("%d", &removeCount) != 1 || removeCount < 1 || removeCount > piles[chosenPile - 1]) {
                printf("Invalid number of stones. Try again.\n");
                while (getchar() != '\n');
                continue;
            }

            piles[chosenPile - 1] -= removeCount;
        } else {
            printf("Computer's turn:\n");
            do {
                chosenPile = (rand() % numPiles) + 1;
            } while (piles[chosenPile - 1] == 0);

            removeCount = (rand() % piles[chosenPile - 1]) + 1;
            printf("Computer removes %d stone(s) from Pile %d.\n", removeCount, chosenPile);
            piles[chosenPile - 1] -= removeCount;
        }

        if (isGameOver(piles, numPiles)) {
            displayPiles(piles, numPiles);
            if (currentPlayer == 1) {
                printf("You took the last stone. You LOSE!\n");
            } else {
                printf("Computer took the last stone. You WIN!\n");
            }
            break;
        }

        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    return 0;
}
