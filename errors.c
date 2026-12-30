#include <stdio.h>
#include <stdlib.h>

#include "errors.h"
#include "commands.h"

int paramsError(int c) {
    switch (c) {
        case CMD_PW: /*pw*/
        case CMD_PB: /*pb*/
            printf("Invalid player description!\n");
            return EXIT_PLAYER;
        case CMD_SIZE: /*size*/
            printf("Invalid board size!\n");
            return EXIT_SIZE;
        case CMD_OUTPUT: /*o*/
            printf("Invalid output file destination!\n");
            return EXIT_OUTPUT;
        case CMD_INPUT: /*i*/
            printf("Invalid input file!\n");
            return EXIT_INPUT;
        case CMD_MOVE:/*neplatný tah při načítání ze souboru*/
            printf("Invalid move!\n");
            return EXIT_MOVE;
    }

    return EXIT_OTHER;
}
