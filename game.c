#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "game.h"

#define BUFFER_SIZE 20      //max velikost uživatelského vstupu
#define PLAYER_HUMAN 0      //identifikátor hráče s bílými
#define PLAYER_MINIMAX 1    //identifikátor minimaxu s bílými
#define WHITE_PIECES 0      //identifikátor bílých kamenů
#define BLACK_PIECES 1      //identifikátor černých kamenů

field *cell(board *b, int r, int c) {
    return &b->c[r * b->size + c];
}

board *initBoard(int size) {
    board *temp = malloc(sizeof(board));    //vytvářená hrací plocha
    int r, c;                       //řádek a sloupec
    int fullRows = size / 2 - 1;    //počet řad s kameny jednoho hráče

    if (!temp) return NULL;

    temp->size = size;
    temp->c = calloc((size_t)size * size, sizeof(field));

    if (!temp->c) {
        free(temp);
        return NULL;
    }

    for (r = 0; r < size; r++) {
        for (c = 0; c < size; c++) {
            field p = WHITE_CELL;   //hodnota aktuální buňky

            if ((r + c) % 2 == 1) { //černá buňka
                if (r < fullRows) { //horní řady
                    p = BLACK;
                }
                else if (r >= size - fullRows) {    //dolní řady
                    p = WHITE;
                }
                else {  //dvě prostřední řady
                    p = EMPTY;
                }
            }

            *cell(temp, r, c) = p;
        }
    }

    return temp;
}

/**
 * @brief vypíše oddělovač řádků hrací plochy
 * 
 * @param[in]   s       velikost plochy
 */
void printSeparator(int s) {
    int i;

    printf("  ");
    for (i = 0; i < s; i++) {
        printf("+---");
    }
    printf("+\n");
}

void printBoard(board *b) {
    int r, c;   //řádek a sloupec
    const char chars[] = {' ', '.', 'w', 'b', 'W', 'B'};    //znaky buněk (pořadí podle enumu field)
    char col = 97;  //pro výpis sloupců (97 => 'a')

    for (r = 0; r < b->size; r++) {
        printSeparator(b->size);

        if (b->size - r < 10) printf(" ");
        printf("%d", (b->size - r));    //číslo řádku

        for (c = 0; c < b->size; c++) { //jednotlivé buňky
            printf("| %c ", chars[*cell(b, r, c)]);
        }
        printf("|\n");
    }
    printSeparator(b->size);
    
    printf(" ");
    for (c = 0; c < b->size; c++) { //písmena sloupců
        printf("  %c ", (col + c));
    }
    printf("\n");
}

void freeBoard(board *b) {
    if (!b) return;

    free(b->c);
    free(b);
}

/**
 * @brief kontroluje, zda existuje zadaný sloupec
 * 
 * @param[in]   c   znak sloupce (a - z)
 * @param[in]   b   odkaz na hrací plochu
 * 
 * @retval  0   znak je nesprávný
 * @retval  1   znak je správný
 */
int checkCol(char c, board *b) {
    if (c < 97 || c > 122 || (c - 97) >= b->size) {
        return 0;
    }

    return 1;
}

/**
 * @brief kontroluje, zda je pohyb zadán správně
 * 
 * @param[in]   input   string příkazu
 * @param[in]   b       odkaz na hrací plochu
 * 
 * @retval  0   příkaz je zadán špatně
 * @retval  1   přikaz je zadán dobře
 */
int checkMove(char *input, board *b) {
    long r;     //pro přetypování řádky
    char *end;  //další znak za číslem

    //kontrola prvního sloupce
    if (!checkCol(input[0], b)) {
        return 0;
    }

    //kontrola prvního řádku + "-"
    input += 1;
    errno = 0;
    r = strtol(input, &end, 10);
    if (end == input || *end != '-' || errno == ERANGE || r < 1 || r > b->size) {
        return 0;
    }

    //kontrola druhého sloupce
    input = end + 1;
    if (!checkCol(input[0], b)) {
        return 0;
    }

    //kontrola druhého řádku a že za ním nic není
    input += 1;
    errno = 0;
    r = strtol(input, &end, 10);
    if (end == input || *end != '\0' || errno == ERANGE || r < 1 || r > b->size) {
        return 0;
    }

    return 1;
}

void play(int who, int pieces, board *b, int *out) {
    char input[BUFFER_SIZE];    //pro input uživatele

    *out = 3;

    //výpis kdo hraje a jaká barva
    printf("(");
    if (pieces == WHITE_PIECES) {
        printf("white");
    }
    else {
        printf("black");
    }
    printf(":");
    if (who == PLAYER_HUMAN) {
        printf("human");
    }
    else {
        printf("minimax");
    }
    printf(")>");

    if (who == PLAYER_HUMAN) { //hraje člověk
        if (!fgets(input, BUFFER_SIZE, stdin)) {    //input uživatele
            *out = 0;
            return;
        }

        if (!strchr(input, '\n')) {     //input je větší než 20 charakterů (zbytek se zahodí)
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        input[strcspn(input, "\r\n")] = '\0';   //smazání enteru

        for (unsigned char *p = (unsigned char *)input; *p; ++p) {  //case-insensitive
            *p = (unsigned char)tolower(*p);
        }

        if (!strcmp(input, "quit")) {   //příkaz "quit"
            *out = 0;
            return;
        }

        if (!strcmp(input, "save")) {   //příkaz "save"
            //save game
            *out = 2;
            return;
        }

        if (checkMove(input, b)) {  //příkaz pohybu (<col><row>-<col><row>)
            return;
        }

        *out = 1;
    }
    else {  //hraje minimax
        //minimax
    }
}