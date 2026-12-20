#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "commands.h"
#include "errors.h"

#define PLAYER_HUMAN 0
#define PLAYER_MINIMAX 1
#define DEFAULT_DEPTH 3
#define DEFAULT_SIZE 8

int main(int argc, char *argv[]) {
    int whitePieces = PLAYER_HUMAN; //kdo má bílé figurky (0 => člověk, 1 => minimax)1
    int depth = DEFAULT_DEPTH;      //hloubka minimaxu
    //int size = DEFAULT_SIZE;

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
                    commandNum = 0;
                    break;
            }
        }
    }

    printf("%d, %d\n", whitePieces, depth);

    return EXIT_SUCCESS;
}