#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

#include "commands.h"
#include "game.h"

int evalCommand(char *c) {
    if (!strcmp(c, "pw")) {
        return CMD_PW;
    }
    if (!strcmp(c, "pb")) {
        return CMD_PB;
    }
    if (!strcmp(c, "size")) {
        return CMD_SIZE;
    }
    if (!strcmp(c, "o")) {
        return CMD_OUTPUT;
    }
    if (!strcmp(c, "i")) {
        return CMD_INPUT;
    }

    return CMD_NONE;
}

int parsePlayer(char *p, int *type, int *depth) {
    char *comma;    /*přijatý string od čárky dál (depth)*/
    int typeLen;    /*délka prvního parametru před čárkou*/
    long d;         /*pro přetypování depth*/
    char *end;      /*koncový charakter u přetypování*/

    comma = strchr(p, ',');
    typeLen = comma ? (size_t)(comma - p) : strlen(p);

    if (typeLen == 5 && !strncmp(p, "human", 5)) {
        *type = PLAYER_HUMAN;
    }
    else if (typeLen == 7 && !strncmp(p, "minimax", 7)) {
        *type = PLAYER_MINIMAX;
    }
    else {
        return 0;
    }

    if (!comma) {
        return 1;
    }

    /*přetypování a přiřazení hloubky minimaxu*/
    errno = 0;
    d = strtol(comma + 1, &end, 10);

    if (!isdigit((unsigned char)comma[1]) || *end != '\0' || errno == ERANGE || d < 0 || d > INT_MAX) {
        return 0;
    }

    if (*type == PLAYER_HUMAN) {
        return 1;
    }

    *depth = (int)d;
    return 1;
}

int parseSize(char *p, int *size) {
    long s;     /*pro přetypování size*/
    char *end;  /*koncový charakter u přetypování*/

    errno = 0;
    s = strtol(p, &end, 10);

    if (!isdigit((unsigned char)p[0]) || *end != '\0' || errno == ERANGE || s < MIN_SIZE || s > MAX_SIZE || s % 2 != 0) {
        return 0;
    }

    *size = (int)s;
    return 1;
}
