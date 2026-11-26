#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum { SUITS = 4, FACES = 13, CARDS = SUITS * FACES };

void shuffle(int deck[SUITS][FACES]);
void deal(const int deck[SUITS][FACES]);

int main(void)
{
    int deck[SUITS][FACES] = {{0}};
    srand((unsigned)time(NULL));
    shuffle(deck);
    deal(deck);
    return 0;
}

void shuffle(int deck[SUITS][FACES])
{
    for (int card = 1; card <= CARDS; ++card) {
        int row;
        int column;
        do {
            row = rand() % SUITS;
            column = rand() % FACES;
        } while (deck[row][column] != 0);
        deck[row][column] = card;
    }
}

void deal(const int deck[SUITS][FACES])
{
    static const char *suit[SUITS] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    static const char *face[FACES] = {
        "Ace", "Deuce", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Jack", "Queen", "King"
    };

    puts("Shuffled deck (cards 1 through 52):");
    for (int card = 1; card <= CARDS; ++card) {
        for (int row = 0; row < SUITS; ++row) {
            for (int column = 0; column < FACES; ++column) {
                if (deck[row][column] == card)
                    printf("%2d. %-7s of %s\n", card, face[column], suit[row]);
            }
        }
    }
}
