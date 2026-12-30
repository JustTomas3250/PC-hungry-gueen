#include <stdio.h>
#include <stdlib.h>

#include "errors.h"

int paramsError(int c) {
    switch (c) {
        case 1: /*pw*/
        case 2: /*pb*/
            printf("Invalid player description!\n");
            return 1;
        case 3: /*size*/
            printf("Invalid board size!\n");
            return 2;
        case 4: /*o*/
            printf("Invalid output file destination!\n");
            return 3;
        case 5: /*i*/
            printf("Invalid input file!\n");
            return 4;
        case 10:/*neplatný tah při načítání ze souboru*/
            printf("Invalid move!\n");
            return 10;
    }

    return -1;
}
