#include <stdio.h>
#include <stdlib.h>

#include "game.h"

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

    for (i = 0; i < s; i++) {
        printf("+---");
    }
    printf("+\n");
}

void printBoard(board *b) {
    int r, c;   //řádek a sloupec
    const char chars[] = {' ', '.', 'w', 'b', 'W', 'B'};    //znaky buněk (pořadí podle enumu field)

    for (r = 0; r < b->size; r++) {
        printSeparator(b->size);

        for (c = 0; c < b->size; c++) {
            printf("| %c ", chars[*cell(b, r, c)]);
        }
        printf("|\n");
    }
    printSeparator(b->size);
}

void freeBoard(board *b) {
    if (!b) return;

    free(b->c);
    free(b);
}