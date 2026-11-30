#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 11
#define COLUMN 10
#define MAX_PARTY 6

int activePokemon = 0;

typedef struct {
    char name[32];
    int hp;
    int maxHp;
    int atk;
} Pokemon;

void getMoves(char name[], char moves[4][32], int damage[4]) {

    if (strcmp(name, "Bulbasaur") == 0) {
        strcpy(moves[0], "Tackle");
        strcpy(moves[1], "Vine Whip");
        strcpy(moves[2], "Razor Leaf");
        strcpy(moves[3], "Seed Bomb");
    }
    else if (strcmp(name, "Charmander") == 0) {
        strcpy(moves[0], "Scratch");
        strcpy(moves[1], "Ember");
        strcpy(moves[2], "Dragon Rage");
        strcpy(moves[3], "Flamethrower");
    }
    else if (strcmp(name, "Squirtle") == 0) {
        strcpy(moves[0], "Tackle");
        strcpy(moves[1], "Water Gun");
        strcpy(moves[2], "Bite");
        strcpy(moves[3], "Hydro Pump");
    }

    damage[0] = 15;
    damage[1] = 20;
    damage[2] = 25;
    damage[3] = 30;
}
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
    char playerName[32];
    char rivalName[32];

    int pX = 1;
    int pY = 9;

    int hp = 100;
    int maxHp = 100;
    int atk= 20;
    int wins = 0;

    int partyCount = 0;
    char walkInput; 
    int mainMenu;
    int pokeChoice;
    Pokemon party[MAX_PARTY];

    printf("MAIN MENU\n1) START GAME\n2) LOAD GAME\n3) QUIT GAME\n");
    scanf("%d", &mainMenu);
    if(mainMenu == 1){
        printf("Proffesor Oak: Hello there! Welcome to the world of POKEMON! My name is OAK!\nProffesor Oak: People call me the POKEMON PROF!\n");
        printf("Proffesor Oak: This world is inhabited by creatures called POKEMON!\nProffesor Oak: For some people, POKEMON are pets. Others use them for fights.\nProffesor Oak: Myself... I study POKEMON as a profession.\n");
        printf("Proffesor Oak: First, what is your name?");
        scanf("%s", playerName);
        printf("Proffesor Oak: Right! So your name is %s!\n", playerName);
        printf("Proffesor Oak: This is my grandson. He's been your rival since you were a baby.\nProffesor Oak: ...Erm, what is his name again?\n");
        scanf("%s", rivalName);
        printf("Proffesor Oak: That's right! I remember now! His name is %s\n", rivalName);
        printf("Proffesor Oak: %s! Your very own POKEMON legend is about to unfold!\nProffesor Oak: A world of dreams and adventures with POKEMON awaits! Let's go!\n", playerName);
        printf("%s: Gramps! I'm fed up with waiting!\n", rivalName );
        printf("Proffesor Oak: %s? Let me think... Oh, that's right, I told you to come! Just wait!\n", rivalName);
        printf("Proffesor Oak: Here, %s! There are 3 POKEMON here! Haha! They are inside the POKE BALLS.\nProffesor Oak: When I was young, I was a serious POKEMON trainer.\nProffesor Oak: In my old age, I have only 3 left, but you can have one!\nChoose!\n", playerName);
        printf("1. Bulbasaur\n2. Charmander\n3. Squirtle\n");
        scanf("%d", &pokeChoice);
        if(pokeChoice == 1){ 
            printf("Proffesor Oak: This POKEMON is really energetic!\n");
            printf("%s: I'll take this one, then!\n", rivalName);
            strcpy(party[0].name, "Bulbasaur");
        }
        else if(pokeChoice == 2){
            printf("Proffesor Oak: This POKEMON is really energetic!\n");
            printf("%s: I'll take this one, then\n!", rivalName);
            strcpy(party[0].name, "Charmander");
        }
        else if(pokeChoice == 3){
            printf("Proffesor Oak: This POKEMON is really energetic!\n");
            printf("%s: I'll take this one, then!\n", rivalName);
            strcpy(party[0].name, "Squirtle");
        }else{
            printf("INVALID STARTER");
            return 0;
        }
        party[0].hp = hp;
        party[0].maxHp = maxHp;
        party[0].atk = atk;

        partyCount = 1;
        printf("You received %s and 10 Poke Balls!\n", party[0].name);
    }
    else if(mainMenu == 2){
        printf("not yet\n");
    }
    else if(mainMenu == 3){
        printf("Thanks for playing!\n");
        return 0;
    }
    else{
        printf("invalid menu\n");
    }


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

        printf("HP: %d/%d | ATK: %d | Wins: %d\n", hp, maxHp, atk, wins);
        printf("P = Player . = grass ^ = Tall grass(Wild Pokemon) W = water L = Leader C = Poke-center\n");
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
        }
        else if (walkInput == '3') {
            
            int exitChoice;

            printf("\nAny unsaved progress will be lost!\n");
            printf("1) Exit Game\n");
            printf("2) Continue Playing\n");

            printf("Choose option: ");
            scanf("%d", &exitChoice);

            if (exitChoice == 1) {
                printf("Thank you for playing!\n");
                break;
            }

            continue;
        }

        if (newX >= 0 && newX < COLUMN &&
        newY >= 0 && newY < ROWS) {

            char destination = map[newY][newX];

            if (destination != '#' && destination != 'W') {

                pX = newX;
                pY = newY;
            } else if (destination == 'L') {
                printf("\nyour rival ig!\n");
            } else if (destination == 'C') {
                printf("Welcome to our Pokemon Center!\nWe heal your Pokemon back to perfect health!\nShall we heal your Pokemon");
                printf("Ok. I'll take your Pokemon for a few seconds");
                printf("Thank you for waiting! We've restored your Pokemon to full health\nWe hope to see you again!");
            } else if (destination == '^' && rand() % 100 < 40){
                printf("Wild Pokemon");
            }

        }
    }
    return 0;
}