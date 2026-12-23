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
    if (r < 0 || r >= b->size || c < 0 || c >= b->size) return NULL;    //mimo hrací plochu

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
    
    printf("  ");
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
 * @param[out]  from    souřadnice, kde figurka je
 * @param[out]  to      souřadnice, kam figurka chce
 * 
 * @retval  0   příkaz je zadán špatně
 * @retval  1   přikaz je zadán dobře
 */
int checkMoveCommand(char *input, board *b, int from[], int to[]) {
    long r;     //pro přetypování řádky
    char *end;  //další znak za číslem

    //kontrola prvního sloupce
    if (!checkCol(input[0], b)) {
        return 0;
    }
    from[1] = input[0] - 97;

    //kontrola prvního řádku + "-"
    input += 1;
    errno = 0;
    r = strtol(input, &end, 10);
    if (end == input || *end != '-' || errno == ERANGE || r < 1 || r > b->size) {
        return 0;
    }
    from[0] = b->size - r;

    //kontrola druhého sloupce
    input = end + 1;
    if (!checkCol(input[0], b)) {
        return 0;
    }
    to[1] = input[0] - 97;

    //kontrola druhého řádku a že za ním nic není
    input += 1;
    errno = 0;
    r = strtol(input, &end, 10);
    if (end == input || *end != '\0' || errno == ERANGE || r < 1 || r > b->size) {
        return 0;
    }
    to[0] = b->size - r;

    return 1;
}

/**
 * @brief dělá pohyb
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   from    kde původně figurka byla
 * @param[in]   to      kde figurka bude po pohybu
 * @param[in]   capture zda se jedná jen o pohyb (0), nebo o braní (1)
 */
void makeMove(board *b, int from[], int to[], int capture) {
    *cell(b, to[0], to[1]) = *cell(b, from[0], from[1]);
    *cell(b, from[0], from[1]) = EMPTY;

    if (capture) {
        *cell(b, (from[0] + to[0]) / 2, (from[1] + to[1]) / 2) = EMPTY;
    }
}

/**
 * @brief kontroluje, zda pohyb je braní
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   from    kde původně figurka byla
 * @param[in]   to      kde figurka bude po pohybu
 * @param[in]   piece   barva hráče, který je na tahu
 * 
 * @retval  0   tah není braní
 * @retval  1   tah je braní
 */
int isTake(board *b, int from[], int to[], field piece) {
    field opposite = piece == WHITE ? BLACK : WHITE;    //barva soupeře
    int dir = piece == WHITE ? -2 : 2;      //směr, kterým figurka může jít
    field *target = cell(b, to[0], to[1]);  //políčko, kam figurka dojde

    if (!target) return 0;  //pokud je cílová pozice mimo hrací plochu

    if (
        to[0] - from[0] == dir &&                                           //správný směr vertikálně (a o 2)
        abs(from[1] - to[1]) == 2 &&                                        //diagonálně o 2
        *cell(b, from[0], from[1]) == piece &&                              //na startu je hráčova figurka
        *target == EMPTY &&                                                 //v cíli je prázdno
        *cell(b, (from[0] + to[0]) / 2, (from[1] + to[1]) / 2) == opposite  //uprostřed je protihráčova figurka
    ) return 1;

    return 0;
}

/**
 * @brief zjišťuje, zda může hráč vzít nějakou figurku protihráči
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   piece   barva hráče, který je na tahu
 * 
 * @retval  0   hráč nemůže vzít nic protihráči
 * @retval  1   hráč má alespoň 1 tah, kdy vezme protihráči figurku
 */
int canTake(board *b, field piece) {
    int r, c;   //row a column
    int dir = piece == WHITE ? -2 : 2;  //směr, kterým figurka může jít

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            if (*cell(b, r, c) != piece) continue;

            //zkusí obě možnosti každé bílé figurky
            if (isTake(b, (int[]){r, c}, (int[]){r + dir, c + 2}, piece) || isTake(b, (int[]){r, c}, (int[]){r + dir, c - 2}, piece)) {
                return 1;
            }
        }
    }

    return 0;
}

void play(int who, int pieces, board *b, int *out) {
    char input[BUFFER_SIZE];    //pro input uživatele
    int from[] = {0, 0};        //kde figurka je
    int to[] = {0, 0};          //kam figurka chce
    field currPiece = (field)(pieces + 2);  //barva figurky podle field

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

        if (checkMoveCommand(input, b, from, to)) {  //příkaz pohybu (<col><row>-<col><row>)
            if (*cell(b, from[0], from[1]) != currPiece) {  //zda je na startovním políčku správná figurka
                *out = 1;
                return;
            }

            if (*cell(b, to[0], to[1]) != EMPTY) {  //zda je v cíli prázdné políčko
                *out = 1;
                return;
            }

            if (canTake(b, currPiece)) {    //pokud hráč může vzít, musí něco vzít
                if (isTake(b, from, to, currPiece)) {
                    makeMove(b, from, to, 1);
                }
                else {  //pokud hráč zahrál cokoli, co není braní
                    *out = 1;
                    return;
                }
            }
            else if (abs(from[1] - to[1]) == 1 && from[0] - to[0] == (pieces * -2 + 1)) { //posun figurky 
                makeMove(b, from, to, 0);
            }
            else {
                *out = 1;
                return;
            }

            return;
        }

        *out = 1;
    }
    else {  //hraje minimax
        //minimax
    }
}