#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "commands.h"

#define PLAYER_HUMAN 0
#define PLAYER_MINIMAX 1

int evalCommand(char *c) {
    if (!strcmp(c, "pw")) return 1;
    if (!strcmp(c, "pb")) return 2;
    if (!strcmp(c, "size")) return 3;
    if (!strcmp(c, "o")) return 4;
    if (!strcmp(c, "i")) return 5;

    return 0;
}

int parsePlayer(char *p, int black, int *type, int *depth) {
    char *comma;    //přijatý string od čárky dál (depth)
    int typeLen;    //délka prvního parametru před čárkou
    long d;         //pro přetypování depth
    char *end;      //koncový charakter u přetypování
    int paramType;  //typ parametru, zda se má přidávat depth, nebo ne

    comma = strchr(p, ',');
    typeLen = comma ? (size_t)(comma - p) : strlen(p);

    if (typeLen == 5 && !strncmp(p, "human", 5)) {  //přečtený typ je "human"
        *type = black ? PLAYER_MINIMAX : PLAYER_HUMAN;
        paramType = PLAYER_HUMAN;
    }
    else if (typeLen == 7 && !strncmp(p, "minimax", 7)) {   //přečtený typ je "minimax"
        *type = black ? PLAYER_HUMAN : PLAYER_MINIMAX;
        paramType = PLAYER_MINIMAX;
    }
    else {
        return 0;
    }

    if (comma == NULL) return 1;

    //přetypování a přiřazení hloubky minimaxu
    errno = 0;
    d = strtol(comma + 1, &end, 10);

    if (end == comma + 1 || *end != '\0' || errno == ERANGE || d < 0) {
        return 0;
    }

    if (paramType == PLAYER_HUMAN) return 1;

    *depth = (int)d;
    return 1;
}

int parseSize(char *p, int *size) {
    long s;     //pro přetypování size
    char *end;  //koncový charakter u přetypování

    errno = 0;
    s = strtol(p, &end, 10);

    if (end == p || *end != '\0' || errno == ERANGE || s < 4 || s > 26 || s % 2 != 0) {
        return 0;
    }

    *size = (int)s;
    return 1;
}