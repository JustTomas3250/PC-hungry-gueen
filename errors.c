#include <stdio.h>
#include <stdlib.h>

#include "errors.h"

int paramsError(int c) {
    switch (c) {
        case 1: //-pw
        case 2: //-pb
            printf("Invalid player description!\n");
            return 1;
    }

    return -1;
}