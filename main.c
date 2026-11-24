#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 11
#define COLUMN 10

struct Pokemon {
    int species;
    int level;
    int xp;
    int maxhp;
    int hp;
    int atk;
}
;
struct Player {
    int balls;
    int potions;
    int py;
    int px;
};

enum Type{Fire, Water, Grass, Normal};

char map[ROWS][COLUMN] = {
    {'#','#','#','#','#','#','#','#','#','#'},
    {'#','.','.','.','.','.','.','.','L','#'},
    {'#','.','C','.','.','^','^','^','.','#'},
    {'#','.','.','.','.','^','^','^','^','#'},
    {'#','.','^','.','.','^','^','^','.','#'},
    {'#','.','^','^','.','.','.','.','.','#'},
    {'#','^','^','^','.','.','W','W','.','#'},
    {'#','.','^','.','.','W','W','W','W','#'},
    {'#','.','^','.','.','W','W','W','W','#'},
    {'#','.','.','.','.','.','W','W','.','#'},
    {'#','#','#','#','#','#','#','#','#','#'}
};


int main() {
    int pX = 1;
    int pY = 9;
    char walkInput; 

    while(1){

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c <COLUMN ; c++) {
                if (r == pY && c == pX) {
                    printf("P  ");
                } else {
                    printf("%c  ", map[r][c]);
                }
            }   
            printf("\n");
        }

        printf("Enter Movement: ");
        scanf(" %c", &walkInput);

        int newX = pX;
        int newY = pY;

        if(walkInput == 'w' || walkInput == 'W'){
            newY--;
        }else if (walkInput == 's' || walkInput == 'S') {
            newY++;
        }
        else if (walkInput == 'a' || walkInput == 'A') {
            newX--;
        }
        else if (walkInput == 'd' || walkInput == 'D') {
            newX++;
        }else if (walkInput == 'q' || walkInput == 'Q') {
            break;
        }

        if (newX >= 0 && newX < COLUMN &&
        newY >= 0 && newY < ROWS) {

            char destination = map[newY][newX];

            if (destination != '#' && destination != 'W') {

                pX = newX;
                pY = newY;
            }
            if (destination == 'L') {
                printf("\nCONGRATS! You found L!\n");
            } else if (destination == 'C') {
                printf("\nCOOL! You found C!\n");
                printf("Press Enter to continue...");
            }

        }
    }
    return 0;
}