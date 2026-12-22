#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "commands.h"
#include "errors.h"
#include "game.h"

#define PLAYER_HUMAN 0      //identifikátor hráče s bílými
#define PLAYER_MINIMAX 1    //identifikátor minimaxu s bílými

#define DEFAULT_DEPTH 3     //základní hloubka minimaxu
#define DEFAULT_SIZE 8      //základní velikost hrací plochy

int main(int argc, char *argv[]) {
    int whitePieces = PLAYER_HUMAN; //kdo má bílé figurky (0 => člověk, 1 => minimax)
    int blackPieces = PLAYER_HUMAN; //kdo má černé figurky (0 => člověk, 1 => minimax)
    int depth = DEFAULT_DEPTH;      //hloubka minimaxu
    int size = DEFAULT_SIZE;        //velikost hrací plochy
    FILE *outputFile;               //výstupní soubor
    FILE *inputFile;                //vstupní soubor

    board *b;

    int i;
    int commandNum = 0;             //číslo přečteného commandu
    char *param;                    //parametr příkazu
    int onMove = 0;                 //kdo je na tahu (0 => bílý, 1 => černý)
    int playOut;                    //výstupní hodnota po tahu (vysvětleno v game.h)

    for (i = 1; i < argc; i++) {
        if (!strncmp(argv[i], "-", 1)) {    //zpracování příkazů
            commandNum = evalCommand(argv[i] + 1);
            if (!commandNum) {  //neexistující příkaz se přeskočí
                continue;
            }

            if (i + 1 >= argc)  //pokud není k příkazu parametr
                return paramsError(commandNum);

            param = argv[++i];

            for (unsigned char *p = (unsigned char *)param; *p; ++p) {  //case-insensitive
                *p = (unsigned char)tolower(*p);
            }

            switch (commandNum) {   //zpracování parametrů příkazů
                case 1: //pw
                    if (!parsePlayer(param, 0, &whitePieces, &depth)) {
                        return paramsError(commandNum);
                    }
                    break;
                case 2: //pb
                    if (!parsePlayer(param, 1, &blackPieces, &depth)) {
                        return paramsError(commandNum);
                    }
                    break;
                case 3: //size
                    if (!parseSize(param, &size)) {
                        return paramsError(commandNum);
                    }
                    break;
                case 4: //o
                    outputFile = fopen(param, "wb");
                    if (!outputFile) {
                        return paramsError(commandNum);
                    }
                    break;
                case 5: //i
                    inputFile = fopen(param, "rb");
                    if (!inputFile) {
                        return paramsError(commandNum);
                    }
                    break;
            }
        }
    }

    b = initBoard(size);

    if (!b) {
        printf("Failed to create board\n");
        return EXIT_FAILURE;
    }

    printBoard(b);

    while (1) { //1 cyklus = 1 tah
        play(onMove ? blackPieces : whitePieces, onMove, b, &playOut);

        if (playOut == 0) {
            break;
        }
        else if (playOut == 1) {
            printf("Invalid move!\n");
            continue;
        }
        else if (playOut == 2) {
            continue;
        }

        printBoard(b);
        onMove = !onMove;
    }

    //úklid
    
    freeBoard(b);

    return EXIT_SUCCESS;
}