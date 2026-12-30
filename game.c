#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "game.h"

field *cell(board *b, int r, int c) {
    if (r < 0 || r >= b->size || c < 0 || c >= b->size) { /*mimo hrací plochu*/
        return NULL;
    }

    return &b->c[r * b->size + c];
}

board *initBoard(int size) {
    board *temp = malloc(sizeof(board));    /*vytvářená hrací plocha*/
    int r, c;                               /*řádek a sloupec*/
    int fullRows = size / 2 - 1;            /*počet řad s kameny jednoho hráče*/

    if (!temp) {
        return NULL;
    }

    temp->size = size;
    temp->c = calloc((size_t)size * size, sizeof(field));

    if (!temp->c) {
        free(temp);
        return NULL;
    }

    for (r = 0; r < size; r++) {
        for (c = 0; c < size; c++) {
            field p = WHITE_CELL;   /*hodnota aktuální buňky*/

            if ((r + c) % 2 == 1) { /*černá buňka*/
                if (r < fullRows) { /*horní řady*/
                    p = BLACK;
                }
                else if (r >= size - fullRows) {    /*dolní řady*/
                    p = WHITE;
                }
                else {  /*dvě prostřední řady*/
                    p = EMPTY;
                }
            }

            *cell(temp, r, c) = p;
        }
    }

    return temp;
}

board *copyBoard(board *b) {
    board *temp = malloc(sizeof(board));    /*vytvářená hrací plocha*/
    int r, c;                               /*řádek a sloupec*/

    if (!temp) {
        return NULL;
    }

    temp->size = b->size;
    temp->c = calloc((size_t)b->size * b->size, sizeof(field));

    if (!temp->c) {
        free(temp);
        return NULL;
    }

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            *cell(temp, r, c) = *cell(b, r, c);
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
    int r, c;   /*řádek a sloupec*/
    const char chars[] = {' ', '.', 'w', 'b', 'W', 'B'};    /*znaky buněk (pořadí podle enumu field)*/
    char col = 'a';  /*pro výpis sloupců*/

    for (r = 0; r < b->size; r++) {
        printSeparator(b->size);

        if (b->size - r < 10) {
            printf(" ");
        }
        printf("%d", (b->size - r));    /*číslo řádku*/

        for (c = 0; c < b->size; c++) { /*jednotlivé buňky*/
            printf("| %c ", chars[*cell(b, r, c)]);
        }
        printf("|\n");
    }
    printSeparator(b->size);
    
    printf("  ");
    for (c = 0; c < b->size; c++) { /*písmena sloupců*/
        printf("  %c ", (col + c));
    }
    printf("\n");
}

void freeBoard(board *b) {
    if (!b) {
        return;
    }

    free(b->c);
    free(b);
}

void printCommandLine(int who, int pieces) {
    printf("(");
    if (!pieces) {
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
}

int readCommand(char *command) {
    unsigned char *ci;  /*pomocná proměnná pro přepsaní řetězce na malá písmena*/

    if (!fgets(command, BUFFER_SIZE, stdin)) {    /*input uživatele*/
        return 0;
    }

    if (!strchr(command, '\n')) {     /*input je větší než 20 charakterů (zbytek se zahodí)*/
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }

    command[strcspn(command, "\r\n")] = '\0';   /*smazání enteru*/

    for (ci = (unsigned char *)command; *ci; ++ci) {  /*case-insensitive*/
        *ci = (unsigned char)tolower(*ci);
    }

    return 1;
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
    if (c < 'a' || (c - 'a') >= b->size) {
        return 0;
    }

    return 1;
}

/**
 * @brief kontroluje, zda je pohyb zadán správně (pouze formátově, ne zda tam figurka opravdu může)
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
    long r;     /*pro přetypování řádky*/
    char *end;  /*další znak za číslem*/

    /*kontrola prvního sloupce*/
    if (!checkCol(input[0], b)) {
        return 0;
    }
    from[1] = input[0] - 'a';

    /*kontrola prvního řádku + "-"*/
    input++;
    errno = 0;
    r = strtol(input, &end, 10);
    if (!isdigit((unsigned char)input[0]) || *end != '-' || errno == ERANGE || r < 1 || r > b->size) {
        return 0;
    }
    from[0] = b->size - r;

    /*kontrola druhého sloupce*/
    input = end + 1;
    if (!checkCol(input[0], b)) {
        return 0;
    }
    to[1] = input[0] - 'a';

    /*kontrola druhého řádku a že za ním nic není*/
    input++;
    errno = 0;
    r = strtol(input, &end, 10);
    if (!isdigit((unsigned char)input[0]) || *end != '\0' || errno == ERANGE || r < 1 || r > b->size) {
        return 0;
    }
    to[0] = b->size - r;

    return 1;
}

/**
 * @brief dělá pohyb
 * 
 * @param[in]   b               odkaz na hrací plochu
 * @param[in]   from            kde původně figurka byla
 * @param[in]   to              kde figurka bude po pohybu
 * @param[in]   capture         zda se jedná jen o pohyb (0), o normální braní (1), nebo o braní dámou (2)
 * @param[in]   pieceToCapture  pokud bere dáma, tento parametr nese souřadnice figurky, kterou dáma vyhodila
 */
void makeMove(board *b, int from[], int to[], int capture, int pieceToCapture[]) {
    *cell(b, to[0], to[1]) = *cell(b, from[0], from[1]);
    *cell(b, from[0], from[1]) = EMPTY;

    if (capture == CAPTURE_MAN) {
        *cell(b, (from[0] + to[0]) / 2, (from[1] + to[1]) / 2) = EMPTY;
    }
    else if (capture == CAPTURE_QUEEN) {
        *cell(b, pieceToCapture[0], pieceToCapture[1]) = EMPTY;
    }
}

int isTake(board *b, int from[], int to[], field piece) {
    field opposite = piece == WHITE ? BLACK : WHITE;                    /*barva soupeře*/
    field oppositeQueen = piece == WHITE ? BLACK_QUEEN : WHITE_QUEEN;   /*soupeřova dáma*/
    field middle;                                                       /*prostřední políčko s figurkou, která se bere*/
    int dir = piece == WHITE ? -2 : 2;                                  /*směr, kterým figurka může jít*/
    field *target = cell(b, to[0], to[1]);                              /*políčko, kam figurka dojde*/

    if (!target) {  /*pokud je cílová pozice mimo hrací plochu*/
        return 0;
    }

    middle = *cell(b, (from[0] + to[0]) / 2, (from[1] + to[1]) / 2);

    if (
        to[0] - from[0] == dir &&                                           /*správný směr vertikálně (a o 2)*/
        abs(from[1] - to[1]) == 2 &&                                        /*diagonálně o 2*/
        *cell(b, from[0], from[1]) == piece &&                              /*na startu je hráčova figurka*/
        *target == EMPTY &&                                                 /*v cíli je prázdno*/
        (middle == opposite || middle == oppositeQueen)                     /*uprostřed je protihráčova figurka*/
    ) {
        return 1;
    }

    return 0;
}

int isPathClear(board *b, int from[], int to[]) {
    int dr = to[0] > from[0] ? 1 : -1;  /*svislý směr*/
    int dc = to[1] > from[1] ? 1 : -1;  /*vodorovný směr*/
    int dist = abs(to[0] - from[0]);    /*vzdálenost bodů*/
    int i;                              /*pro cyklus*/

    for (i = 1; i < dist; i++) {
        if (*cell(b, from[0] + i * dr, from[1] + i * dc) != EMPTY) {    /*pokud není políčko prázdné*/
            return 0;
        }
    }

    return 1;
}

/**
 * @brief kontroluje, zda se jedná o pohyb královny (diagonálně)
 * 
 * @param[in]   from    odkud se hýbe
 * @param[in]   to      kam se hýbe
 * 
 * @retval  0   pohyb není diagonální
 * @retval  1   ano, je to diagonální pohyb
 */
int isQueenMove(int from[], int to[]) {
    int diff[2];    /*rozdíl pozic odkud a kam dáma jde*/

    diff[0] = from[0] - to[0];
    diff[1] = from[1] - to[1];

    if (abs(diff[0]) == abs(diff[1])) {
        return 1;
    }
    return 0;
}

int isQueenTake(board *b, int from[], int to[], field queen, int oppPiece[]) {
    field *target = cell(b, to[0], to[1]);                                  /*políčko, kam figurka dojde*/
    int diff[2];                                                            /*směrový vektor, kam se dáma posouvá*/
    int dist;                                                               /*vzdálenost, o kolik se posouvá*/
    int i;
    int countPieces = 0;                                                    /*počet figurek, které dáma přeskočí*/
    field piece;                                                            /*odkaz na políčko, které dáma přeskakovala*/
    field opposite = queen == WHITE_QUEEN ? BLACK : WHITE;                  /*barva soupeře*/
    field oppositeQueen = queen == WHITE_QUEEN ? BLACK_QUEEN : WHITE_QUEEN; /*barva soupeřovi dámy*/
    field man = queen == WHITE_QUEEN ? WHITE : BLACK;

    if (!target) {  /*pokud je cílová pozice mimo hrací plochu*/
        return 0;
    }

    diff[0] = to[0] - from[0];
    diff[1] = to[1] - from[1];
    dist = abs(diff[0]);

    if (
        isQueenMove(from, to) &&                /*je to pohyb dámou*/
        *cell(b, from[0], from[1]) == queen &&  /*na startu je hráčova dáma*/
        *target == EMPTY                        /*cíl je prázdný*/
    ) {
        diff[0] /= dist;
        diff[1] /= dist;

        for (i = 1; i < dist; i++) {    /*projede všechny políčka, která dáma přeskočila*/
            piece = *cell(b, from[0] + i * diff[0], from[1] + i * diff[1]);

            if (piece == opposite || piece == oppositeQueen) {  /*pokud je na daném políčku soupeř*/
                if (oppPiece) { /*pozice políčka*/
                    oppPiece[0] = from[0] + i * diff[0];
                    oppPiece[1] = from[1] + i * diff[1];
                }
                countPieces++;
            }
            else if (piece == queen || piece == man) {    /*přeskočila svou figurku (to nemůže)*/
                return 0;
            }
        }

        if (countPieces == 1) {
            return 1;
        }
    }

    return 0;
}

int queenCanTake(board *b, field queen) {
    int r, c;           /*row a column*/
    int i, j, k;        /*pro cykly*/
    int from[2], to[2]; /*odkud a kam dáma jde*/

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            if (*cell(b, r, c) != queen) {
                continue;
            }

            from[0] = r;
            from[1] = c;

            for (i = 2; i < b->size; i++) {
                for (j = -1; j <= 1; j += 2) {
                    for (k = -1; k <= 1; k += 2) {
                        to[0] = r + j * i;
                        to[1] = c + k * i;

                        if (isQueenTake(b, from, to, queen, NULL)) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}

int canTake(board *b, field piece) {
    int r, c;                           /*row a column*/
    int i;                              /*pro cyklus*/
    int dir = piece == WHITE ? -2 : 2;  /*směr, kterým figurka může jít*/
    int from[2], to[2];                 /*odkud a kam figurka jde*/

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            if (*cell(b, r, c) != piece) {
                continue;
            }

            from[0] = r;
            from[1] = c;
            to[0] = r + dir;

            for (i = -2; i <= 2; i += 4) {  /*zkusí obě možnosti každé figurky dané barvy*/
                to[1] = c + i;

                if (isTake(b, from, to, piece)) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

void moveToCommand(board *b, int from[], int to[], char *command) {
    sprintf(command, "%c%d-%c%d", from[1] + 'a', b->size - from[0], to[1] + 'a', b->size - to[0]);
}

void play(int pieces, board *b, char *command, int *out, int *draw) {
    int from[] = {0, 0};                    /*kde figurka je*/
    int to[] = {0, 0};                      /*kam figurka chce*/

    *out = PLAY_OK;

    if (!strcmp(command, "quit")) { /*příkaz "quit"*/
        *out = PLAY_QUIT;
        return;
    }

    if (!strcmp(command, "save")) { /*příkaz "save"*/
        *out = PLAY_SAVE;
        return;
    }

    if (!checkMoveCommand(command, b, from, to)) {
        *out = PLAY_INVALID;
        return;
    }

    if (!move(b, pieces, from, to, draw)) {
        *out = PLAY_INVALID;
    }
}

int move(board *b, int pieces, int from[], int to[], int *draw) {
    field currPiece = !pieces ? WHITE : BLACK;          /*barva figurky podle field*/
    field queen = !pieces ? WHITE_QUEEN : BLACK_QUEEN;  /*hráčova dáma*/
    int oppPiece[] = {0, 0};                            /*pozice figurky protihráče, pokud hráčova dáma bere*/

    if (*cell(b, from[0], from[1]) != currPiece && *cell(b, from[0], from[1]) != queen) {  /*zda je na startovním políčku správná figurka*/
        return 0;
    }

    if (*cell(b, to[0], to[1]) != EMPTY) {  /*zda je v cíli prázdné políčko*/
        return 0;
    }

    if (queenCanTake(b, queen)) {   /*nějaká dáma může brát*/
        if (!isQueenTake(b, from, to, queen, oppPiece)) {
            return 0;
        }
        makeMove(b, from, to, CAPTURE_QUEEN, oppPiece);
        *draw = 0;
    }
    else if (canTake(b, currPiece)) {    /*pokud hráč může vzít jinak než dámou*/
        if (!isTake(b, from, to, currPiece)) {
            return 0;
        }
        makeMove(b, from, to, CAPTURE_MAN, NULL);
        *draw = 0;
    }
    else if (*cell(b, from[0], from[1]) == queen) {     /*posun dámy*/
        if (!isQueenMove(from, to) || !isPathClear(b, from, to)) {
            return 0;
        }
        makeMove(b, from, to, CAPTURE_NONE, NULL);
        (*draw)++;
    }
    else if (abs(from[1] - to[1]) == 1 && from[0] - to[0] == (pieces * -2 + 1)) { /*posun figurky*/
        makeMove(b, from, to, CAPTURE_NONE, NULL);
        (*draw)++;
    }
    else {  /*neplatný posun figurky*/
        return 0;
    }

    /*pokud je figurka na poslední pozici hrací plochy, přemnění se na dámu*/
    if (*cell(b, to[0], to[1]) == currPiece) {
        if (currPiece == WHITE) {
            if (to[0] == 0) {
                *cell(b, to[0], to[1]) = WHITE_QUEEN;
                *draw = 0;
            }
        }
        else {
            if (to[0] == b->size - 1) {
                *cell(b, to[0], to[1]) = BLACK_QUEEN;
                *draw = 0;
            }
        }
    }

    return 1;
}

int checkWin(board *b, int onMove) {
    int r, c;                                               /*řádek a sloupec plochy*/
    field opposite = onMove ? WHITE : BLACK;                /*barva protihráče*/
    field oppQueen = onMove ? WHITE_QUEEN : BLACK_QUEEN;    /*dáma protihráče*/

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            if (*cell(b, r, c) == opposite || *cell(b, r, c) == oppQueen) { /*nalezla se alespoň jedna protihráčova figurka*/
                return 0;
            }
        }
    }

    return 1;
}

/**
 * @brief zjišťuje, zda se může daná figurka pohnout
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   piece   barva a typ dané figurky
 * @param[in]   r       řádek, na kterém daná figurka je
 * @param[in]   c       sloupec, na kterém daná figurka je
 * 
 * @retval  0   figurka se nemůže pohnout (nebo to není vůbec figurka)
 * @retval  1   figurka má alespoň jednu možnost pohybu
 */
int canMove(board *b, field piece, int r, int c) {
    int dir = piece == WHITE ? -1 : 1;  /*směr, kterým figurka může jít*/
    int dr, dc;                         /*posun v řádku a sloupci*/
    field *target;                      /*sousední políčko*/

    if (piece == EMPTY || piece == WHITE_CELL) {    /*daná pozice není prázdná*/
        return 0;
    }

    for (dr = -1; dr <= 1; dr += 2) {
        if ((piece == WHITE || piece == BLACK) && dr != dir) {  /*kontrola normálních kamenů*/
            continue;
        }

        for (dc = -1; dc <= 1; dc += 2) {   /*kontrola dámy*/
            target = cell(b, r + dr, c + dc);

            if (target && *target == EMPTY) {
                return 1;
            }
        }
    }

    return 0;
}

int checkNoMoves(board *b, int onMove) {
    int r, c;                                               /*row a column plochy*/
    field piece;                                            /*co je na daném políčku*/
    field opposite = onMove ? WHITE : BLACK;                /*barva protihráče*/
    field oppQueen = onMove ? WHITE_QUEEN : BLACK_QUEEN;    /*dáma protihráče*/

    if (canTake(b, opposite) || queenCanTake(b, oppQueen)) {    /*protihráč může vzít*/
        return 0;
    }

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            piece = *cell(b, r, c);

            if (piece != opposite && piece != oppQueen) {   /*nejedná se o figurky protihráče*/
                continue;
            }

            if (canMove(b, piece, r, c)) {
                return 0;
            }
        }
    }

    return 1;
}