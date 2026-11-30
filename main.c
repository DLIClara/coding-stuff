#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 11
#define COLUMN 10
#define MAX_PARTY 6
#define MAX_HISTORY 10

char commandHistory[MAX_HISTORY]; //last 10 commands
int historyCount = 0;

int activePokemon = 0;

//everything a pokemon needs
typedef struct {
    char name[32];
    int hp;
    int maxHp;
    int atk;
} Pokemon;

//everything that needs to be saved
typedef struct {
    char playerName[32];
    char rivalName[32];

    int pX;
    int pY;

    int hp;
    int maxHp;
    int atk;

    int rivalDefeated;
    int wins;

    int partyCount;
    char walkInput; 
    int mainMenu;
    int pokeChoice;
    Pokemon party[MAX_PARTY];
    int pokeballs;

    char rivalPokemon[32];
    int rivalHp;
    int rivalAtk;

    int activePokemon;

} SaveData;

//save to a file
void saveGame(SaveData *data) {
    FILE *file = fopen("savegame.dat", "wb");

    if (file == NULL) {
        printf("Failed to save game!\n");
        return;
    }
    fwrite(data, sizeof(SaveData), 1, file);
    fclose(file);
    
    printf("\nGame saved successfully!\n");
}

//laod a file
int loadGame(SaveData *data) {
    FILE *file = fopen("savegame.dat", "rb");

    if (file == NULL) {
        printf("No saved game found!\n");
        return 0;
    }

    int success = fread(data, sizeof(SaveData), 1, file);

    fclose(file);

    if (data->partyCount < 1 ||
        data->partyCount > MAX_PARTY ||
        data->activePokemon < 0 ||
        data->activePokemon >= data->partyCount ||
        data->pX < 1 || data->pX >= COLUMN - 1 ||
        data->pY < 1 || data->pY >= ROWS - 1) {

        printf("Invalid save data!\n");
        return 0;
    }

    printf("\nGame loaded successfully!\n");

    return 1;
}

//assign 4 moves to a pokemon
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
    else if (strcmp(name, "Pikachu") == 0) {
        strcpy(moves[0], "Quick Attack");
        strcpy(moves[1], "Thunder Shock");
        strcpy(moves[2], "Electro Ball");
        strcpy(moves[3], "Thunderbolt");
    }
    else if (strcmp(name, "Pidgey") == 0) {
        strcpy(moves[0], "Tackle");
        strcpy(moves[1], "Gust");
        strcpy(moves[2], "Quick Attack");
        strcpy(moves[3], "Wing Attack");
    }
    else if (strcmp(name, "Rattata") == 0) {
        strcpy(moves[0], "Tackle");
        strcpy(moves[1], "Quick Attack");
        strcpy(moves[2], "Bite");
        strcpy(moves[3], "Hyper Fang");
    }
    else if (strcmp(name, "Caterpie") == 0) {
        strcpy(moves[0], "Tackle");
        strcpy(moves[1], "String Shot");
        strcpy(moves[2], "Bug Bite");
        strcpy(moves[3], "Snore");
    }
    else if (strcmp(name, "Weedle") == 0) {
        strcpy(moves[0], "Poison Sting");
        strcpy(moves[1], "String Shot");
        strcpy(moves[2], "Bug Bite");
        strcpy(moves[3], "Tackle");
    }
    else if (strcmp(name, "Oddish") == 0) {
        strcpy(moves[0], "Absorb");
        strcpy(moves[1], "Acid");
        strcpy(moves[2], "Mega Drain");
        strcpy(moves[3], "Razor Leaf");
    }
    else {
        strcpy(moves[0], "Tackle");
        strcpy(moves[1], "Scratch");
        strcpy(moves[2], "Quick Attack");
        strcpy(moves[3], "Headbutt");
    }

    damage[0] = 15;
    damage[1] = 20;
    damage[2] = 25;
    damage[3] = 30;
}

//displays the party and return the index of the Pokemon selected by the player
int switchPokemon(Pokemon party[], int partyCount, int activePokemon){
    int choice;

    printf("\n===== YOUR POKEMON PARTY =====\n");

    for (int i = 0; i < partyCount; i++) {
        printf("%d) %s | HP: %d/%d", i + 1, party[i].name, party[i].hp, party[i].maxHp);
        if (i == activePokemon) {
            printf(" [ACTIVE]");
        }
        if (party[i].hp <= 0) {
            printf(" [FAINTED]");
        }

        printf("\n");
    }

    printf("0) Cancel\n");
    printf("Choose Pokemon: \n");
    scanf("%d", &choice);

    if (choice == 0) {
        return activePokemon;
    }
    if (choice < 1 || choice > partyCount) {
        printf("Invalid Pokemon!\n");
        return activePokemon;
    }
    if (party[choice - 1].hp <= 0) {
        printf("This Pokemon has fainted!\n");
        return activePokemon;
    }
    if (choice - 1 == activePokemon) {
        printf("This Pokemon is already active!\n");
        return activePokemon;
    }
    activePokemon = choice - 1;

    printf("Go! %s!\n", party[activePokemon].name);

    return activePokemon;
}

//map
char map[ROWS][COLUMN] = {
    {'#','#','#','#','#','#','#','#','#','#'},
    {'#','.','.','.','.','.','.','.','R','#'},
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

//records the command used
void addCommand(char command) {
    if (historyCount < MAX_HISTORY) {
        commandHistory[historyCount] = command;
        historyCount++;
    } 
    else {
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            commandHistory[i] = commandHistory[i + 1];
        }

        commandHistory[MAX_HISTORY - 1] = command;
    }
}

//shows the commands used
void showHistory() {
    if (historyCount == 0) {
        printf("No previous commands.\n");
        return;
    }
    for (int i = 0; i < historyCount; i++) {
        printf("%d) %c\n", i + 1, commandHistory[i]);
    }
}


int main() {
    char playerName[32]; //the names for player and rival
    char rivalName[32];

    int pX = 1; // coordinates for player
    int pY = 9;

    int hp = 100; //initial stats for starter
    int maxHp = 100;
    int atk= 20;

    int rivalDefeated = 0; //how many wins
    int wins = 0;

    int partyCount = 0;
    char walkInput; 
    int mainMenu;
    int pokeChoice;
    Pokemon party[MAX_PARTY];
    int pokeballs = 10;

    char rivalPokemon[32]; //rival stats
    int rivalHp = 120;
    int rivalAtk = 20;

    srand(time(NULL)); //random number generator

    printf("MAIN MENU\n1) START GAME\n2) LOAD GAME\n3) QUIT GAME\n");
    scanf("%d", &mainMenu);
    if(mainMenu == 1){
        printf("Proffesor Oak: Hello there! Welcome to the world of POKEMON! My name is OAK!\nProffesor Oak: People call me the POKEMON PROF!\n");
        printf("Proffesor Oak: This world is inhabited by creatures called POKEMON!\nProffesor Oak: For some people, POKEMON are pets. Others use them for fights.\nProffesor Oak: Myself... I study POKEMON as a profession.\n");
        printf("Proffesor Oak: First, what is your name?\n");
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
        if(pokeChoice == 1){ //choose a starter
            printf("Proffesor Oak: This POKEMON is really energetic!\n");
            strcpy(rivalPokemon, "Charmander");
            printf("%s: I'll take this one, then!\n", rivalName);
            strcpy(party[0].name, "Bulbasaur");
        }
        else if(pokeChoice == 2){
            printf("Proffesor Oak: This POKEMON is really energetic!\n");
            strcpy(rivalPokemon, "Squirtle");
            printf("%s: I'll take this one, then\n!", rivalName);
            strcpy(party[0].name, "Charmander");
        }
        else if(pokeChoice == 3){
            printf("Proffesor Oak: This POKEMON is really energetic!\n");
            strcpy(rivalPokemon, "Bulbasaur");
            printf("%s: I'll take this one, then!\n", rivalName);
            strcpy(party[0].name, "Squirtle");
        }
        else{
            printf("INVALID STARTER\n");
            return 0;
        }
        party[0].hp = hp;
        party[0].maxHp = maxHp;
        party[0].atk = atk;

        partyCount = 1;
        printf("You received %s and 10 Poke Balls!\n", party[0].name);
    }
    else if(mainMenu == 2){//load save file
        SaveData data;
        if (loadGame(&data) == 0) {
            return 0;
        }
        strcpy(playerName, data.playerName);
        strcpy(rivalName, data.rivalName);

        pX = data.pX;
        pY = data.pY;

        pokeChoice = data.pokeChoice;

        partyCount = data.partyCount;
        activePokemon = data.activePokemon;

        for (int i = 0; i < partyCount; i++) {
            party[i] = data.party[i];
        }

        pokeballs = data.pokeballs;
        wins = data.wins;

        rivalDefeated = data.rivalDefeated;
        strcpy(rivalPokemon, data.rivalPokemon);

        hp = party[activePokemon].hp;
        maxHp = party[activePokemon].maxHp;
        atk = party[activePokemon].atk;

        printf("\nWelcome back, %s!\n", playerName);

    }
    else if(mainMenu == 3){ //quit game
        printf("Thanks for playing!\n");
        return 0;
    }
    else{
        printf("invalid menu\n");
    }


    while(1){
        for (int r = 0; r < ROWS; r++) { //draws map
            for (int c = 0; c <COLUMN ; c++) {
                if (r == pY && c == pX) {
                    printf("P  ");
                } 
                else {
                    printf("%c  ", map[r][c]);
                }
            }   
            printf("\n");
        }

        printf("Active Pokemon: %s\n", party[activePokemon].name);
        printf("HP: %d/%d | ATK: %d | Wins: %d | Pokeballs: %d\n", hp, maxHp, atk, wins, pokeballs);
        printf("P = Player . = grass ^ = Tall grass(Wild Pokemon) W = water L = Leader C = Poke-center\n");
        printf("Enter Movement: \n");
        scanf(" %c", &walkInput);

        int newX = pX;
        int newY = pY;

        if(walkInput == 'w' || walkInput == 'W'){//walking
            newY--;
        }
        else if (walkInput == 's' || walkInput == 'S') {
            newY++;
        }
        else if (walkInput == 'a' || walkInput == 'A') {
            newX--;
        }
        else if (walkInput == 'd' || walkInput == 'D') {
            newX++;
        }
        else if (walkInput == '3') {//quit game
            int exitChoice;

            printf("\nAny unsaved progress will be lost!\n");
            printf("1) Exit Game\n");
            printf("2) Continue Playing\n");

            printf("Choose option: \n");
            scanf("%d", &exitChoice);

            if (exitChoice == 1) {
                printf("Thank you for playing!\n");
                break;
            }

            continue;
        }
        else if (walkInput == 'b' || walkInput == 'B'){ //bag
            party[activePokemon].hp = hp;
            activePokemon = switchPokemon(party, partyCount, activePokemon);
            hp = party[activePokemon].hp;
            maxHp = party[activePokemon].maxHp;
            atk = party[activePokemon].atk;
            continue;
        }
        else if (walkInput == 'v' || walkInput == 'V'){ //save
            SaveData data = {0};

            party[activePokemon].hp = hp;

            strcpy(data.playerName, playerName);
            strcpy(data.rivalName, rivalName);

            data.pX = pX;
            data.pY = pY;

            data.pokeChoice = pokeChoice;

            data.partyCount = partyCount;
            data.activePokemon = activePokemon;
            for (int i = 0; i < partyCount; i++) {
                data.party[i] = party[i];
            }

            data.pokeballs = pokeballs;
            data.wins = wins;

            data.rivalDefeated = rivalDefeated;
            strcpy(data.rivalPokemon, rivalPokemon);

            saveGame(&data);

            continue;
        }

        if (walkInput == 'h' || walkInput == 'H') {//shows the last 10 commands
            showHistory();
            continue;
        }

        if (walkInput == 'w' || walkInput == 'W' ||
            walkInput == 'a' || walkInput == 'A' ||
            walkInput == 's' || walkInput == 'S' ||
            walkInput == 'd' || walkInput == 'D' ||
            walkInput == '3') {

            addCommand(walkInput);
        }

        if (newX >= 0 && newX < COLUMN && newY >= 0 && newY < ROWS) {
            char destination = map[newY][newX];

            if (destination != '#' && destination != 'W') { //prevents players to walk into wall or water
                pX = newX;
                pY = newY;
            } 
            if (destination == 'R' && rivalDefeated == 1) { //rival tile
                printf("%s: You've already beaten me!\n", rivalName);
            } 
            else if (destination == 'R' && partyCount < 2) {
                printf("%s: You're not ready to battle me yet!\n", rivalName);
                printf("%s: Come back when you have at least 2 Pokemon!\n", rivalName);
                printf("Your current Pokemon: %d/2\n", partyCount);
            }
            if (destination == 'C') { //pokemon center tile to heal
                printf("Welcome to our Pokemon Center!\nWe heal your Pokemon back to perfect health!\nShall we heal your Pokemon\n");
                printf("Ok. I'll take your Pokemon for a few seconds\n");
                for (int i = 0; i < partyCount; i++) {
                    party[i].hp = party[i].maxHp;
                }
                hp = party[activePokemon].hp;
                maxHp = party[activePokemon].maxHp;
                printf("Thank you for waiting! We've restored your Pokemon to full health\nWe hope to see you again!\n");
            } 
            if ((destination == '^' && rand() % 100 < 40) || (destination == 'R' && rivalDefeated == 0 && partyCount >= 2)){ //battle tile (whether from wild pokemon or rival)
                int isRivalBattle = (destination == 'R');

                char wildName[32];

                int wildMaxHp;
                int wildHp;
                int wildAtk;
                int battleChoice = 0;
                int caught = 0;


                if (isRivalBattle == 1) { //rival battle
                    strcpy(wildName, rivalPokemon);

                    wildMaxHp = rivalHp;
                    wildHp = wildMaxHp;
                    wildAtk = rivalAtk;

                    printf("\n%s: Hey, %s!\n", rivalName, playerName);
                    printf("%s: Let's see how strong you've become!\n", rivalName);

                    printf("\n%s challenges you to a battle!\n", rivalName);
                    printf("%s sent out %s!\n", rivalName, wildName);
                }
                else{
                    char wildPokemon[][32] = {//all wild pokemon species
                        "Pidgey",
                        "Rattata",
                        "Caterpie",
                        "Pikachu",
                        "Weedle",
                        "Oddish"
                    };

                    int wildIndex = rand() % 6;

                    strcpy(wildName, wildPokemon[wildIndex]);

                    wildMaxHp = 50;
                    wildHp = wildMaxHp;
                    wildAtk = 15;

                    printf("\nA wild %s appeared!\n", wildName);
                }
                printf("Go! %s!\n", party[activePokemon].name);
                while(hp > 0 && wildHp > 0){
                    char moves[4][32];
                    int moveDamage[4];
                    getMoves(party[activePokemon].name, moves, moveDamage);
                    printf("\n%s HP: %d/%d | %s HP: %d/%d\n", party[activePokemon].name, hp, maxHp, wildName, wildHp, wildMaxHp);
                    for (int i = 0; i < 4; i++) {
                        printf("%d) %s\n", i + 1, moves[i]);
                    }

                    if (isRivalBattle == 0) {
                        printf("5) Run\n");
                        printf("6) ThrowS Poke Ball (%d remaining)\n",pokeballs);
                    } 
                    else {
                        printf("5) Run (Unavailable)\n");
                        printf("6) Catch (Unavailable)\n");
                    }
                    printf("7) Switch Pokemon\n");

                    printf("Choose action: ");
                    scanf("%d", &battleChoice);
                    if (battleChoice >= 1 && battleChoice <= 5) {//records battle choice as commands
                        addCommand(battleChoice + '0');
                    }
                    if (battleChoice >= 1 && battleChoice <= 4) { //use one of the 4 moves
                        int damage = moveDamage[battleChoice - 1] * atk /20;

                        printf("%s used %s!\n", party[activePokemon].name, moves[battleChoice - 1]);
                        if (rand() % 4 == 0) {
                            damage *= 2;
                            printf("A critical hit!\n");
                        }
                        wildHp -= damage;
                        if (wildHp < 0) {
                            wildHp = 0;
                        }
                        printf("It dealt %d damage!\n", damage);
                        if (wildHp > 0) {
                            hp -= wildAtk;

                            printf("%s attacked for %d damage!\n", wildName, wildAtk);
                        }
                    } 
                    else if (battleChoice == 5) { //run
                        if (isRivalBattle == 1) {
                            printf("You can't run from a trainer battle!\n");
                            continue;
                        }
                        printf("Got away safely!\n");
                        break;
                    }
                    else if (battleChoice == 6){//catch
                        if (isRivalBattle == 1) {
                            printf("You can't catch another trainer's Pokemon!\n");
                            continue;
                        }
                        if (partyCount >= MAX_PARTY){
                            printf("Your Pokemon party is full!\n");
                            continue;
                        }
                        if (pokeballs <= 0){
                            printf("You have no Pokeballs left!\n");
                            continue;
                        }
                        pokeballs--;
                        printf("You threw a Pokeball at %s!\n", wildName);

                        int catchChance = 100 - (wildHp * 80 / wildMaxHp);
                        int catchRoll = rand() % 100;

                        if (catchRoll < catchChance){
                            printf("Gotcha! %s was caught!\n", wildName);
                            strcpy(party[partyCount].name, wildName);
                            party[partyCount].hp = wildHp;
                            party[partyCount].maxHp = wildMaxHp;
                            party[partyCount].atk = wildAtk;
                            partyCount++;
                            caught = 1;
                            printf("%s was added to your party!\n", wildName);
                            break;
                        } 
                        else{
                            printf("Oh no! %s broke free!\n", wildName);
                            hp -= wildAtk;
                            printf("%s attacked for %d damge!\n", wildName, wildAtk);
                        }
                    } 
                    else if (battleChoice == 7){//switch pokemon
                        int previousPokemon = activePokemon;

                        party[activePokemon].hp = hp;

                        activePokemon = switchPokemon(party, partyCount, activePokemon);

                        hp = party[activePokemon].hp;
                        maxHp = party[activePokemon].maxHp;
                        atk = party[activePokemon].atk;

                        if (previousPokemon != activePokemon) {

                            hp -= wildAtk;

                            printf("%s attacked your new Pokemon for %d damage!\n", wildName, wildAtk);
                        }
                    }

                    if (hp < 0) { //makes sure the hp isnt negative
                        hp = 0;
                    }

                    party[activePokemon].hp = hp;

                    if (hp <= 0) { //checks if pokemon is fainted
                        printf("%s fainted!\n",
                        party[activePokemon].name);

                        int availablePokemon = 0;

                        for (int i = 0; i < partyCount; i++) {
                            if (party[i].hp > 0) {
                                availablePokemon++;
                            }
                        }

                        if (availablePokemon == 0) {
                            break;
                        }

                        printf("Choose another Pokemon!\n");

                        do {
                            activePokemon = switchPokemon(party, partyCount, activePokemon);
                        } while (party[activePokemon].hp <= 0);

                        hp = party[activePokemon].hp;
                        maxHp = party[activePokemon].maxHp;
                        atk = party[activePokemon].atk;
                    }
                    party[activePokemon].hp = hp;
                }
                if (caught == 1){
                    printf("Pokemon succesfully captured\n");
                }
                else if (wildHp <= 0){ //increase win if beats wild pokemon
                    wins++;
                    printf("YOu defeated %s! Total Wins: %d\n", wildName, wins);
                    if (isRivalBattle == 1) { //rival is defeated and gives 5 pokeballs
                        rivalDefeated = 1;

                        printf("\nYou defeated rival %s!\n", rivalName);

                        printf("%s: Wow! You've gotten stronger!\n", rivalName);

                        printf("%s: I'll beat you next time!\n", rivalName);

                        pokeballs += 5;

                        printf("You received 5 Poke Balls!\n");
                    }
                    else if (hp <= 0){ //game over
                        printf("Your pokemon has fainted! Game over.\n");
                        break;
                    }
                }
            }
        }
    }
    return 0;
}