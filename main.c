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
    int whitePieces = PLAYER_HUMAN; //kdo má bílé figurky (0 => člověk, 1 => minimax)1
    int depth = DEFAULT_DEPTH;      //hloubka minimaxu
    int size = DEFAULT_SIZE;        //velikost hrací plochy
    FILE *outputFile;               //výstupní soubor
    FILE *inputFile;                //vstupní soubor

    board *b;

    int commandNum = 0;             //číslo přečteného commandu
    char *param;                    //parametr příkazu
    int i;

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

            switch (commandNum) {
                case 1: //pw
                case 2: //pb
                    if (!parsePlayer(param, commandNum - 1, &whitePieces, &depth)) {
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

    freeBoard(b);

    return EXIT_SUCCESS;
}