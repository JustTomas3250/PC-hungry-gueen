#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "files.h"
#include "game.h"
#include "commands.h"
#include "errors.h"

void *initCommands() {
    commands_t *temp = malloc(sizeof(commands_t));

    if (!temp) return NULL;

    temp->value = NULL;
    temp->next = NULL;

    return temp;
}

int addCommand(commands_t *c, char *value) {
    commands_t *temp = initCommands();

    if (!temp) return 0;
    temp->value = malloc(strlen(value) + 1);

    if (!temp->value) {
        free(temp);
        return 0;
    }

    strcpy(temp->value, value);

    while (c->next) {
        c = c->next;
    }
    c->next = temp;

    return 1;
}

void freeCommands(commands_t *c) {
    commands_t *next;

    while (c) {
        next = c->next;
        free(c->value);
        free(c);
        c = next;
    }
}

int saveFile(commands_t *c, FILE *f, int white, int black, int size, int depth) {
    char *pwpb[] = {"pw", "pb"};
    int wb[] = {white, black};
    int i;

    if (!f) return 0;

    rewind(f);

    for (i = 0; i < 2; i++) {
        if (!wb[i]) {
            fprintf(f, "[%s human]\n", pwpb[i]);
        }
        else {
            fprintf(f, "[%s human %d]\n", pwpb[i], depth);
        }
    }

    fprintf(f, "[size %d]\n[game]\n", size);

    for (c = c->next; c; c = c->next) {
        fprintf(f, "%s\n", c->value);
    }

    return fflush(f) == 0 && !ferror(f);
}

int readFileParams(FILE *f, int *white, int *black, int *depth, int *size) {
    char input[BUFFER_SIZE];    //řádek souboru
    int end;                    //poslední znak přečteného řádku
    int temp;                   //pomocná proměnná pro zpracovaná data

    while (fgets(input, BUFFER_SIZE, f)) {  //čtení řádek po řádku
        end = strcspn(input, "\n\r");
        input[end] = '\0';

        for (unsigned char *p = (unsigned char *)input; *p; ++p) {  //case-insensitive
            *p = (unsigned char)tolower(*p);
        }

        if (input[end - 1] != ']') {    //příkaz nekončí ]
            continue;
        }
        
        if (!strncmp(input, "[pw", 2)) { //pw
            input[end - 1] = '\0';

            if (!parsePlayer(input + 4, &temp, depth)) {
                return 1;
            }

            if (*white == PLAYER_UNCHANGED) {   //nezměnilo se to parametry
                *white = temp;
            }
            continue;
        }

        if (!strncmp(input, "[pb", 2)) { //pb
            input[end - 1] = '\0';

            if (!parsePlayer(input + 4, &temp, depth)) {
                return 1;
            }

            if (*black == PLAYER_UNCHANGED) {
                *black = temp;
            }
            continue;
        }

        if (!strncmp(input, "[size", 4)) {   //size
            input[end - 1] = '\0';

            if (!parseSize(input + 6, &temp)) {
                return 2;
            }

            if (*size == SIZE_UNCHANGED) {
                *size = temp;
            }
            continue;
        }

        if (!strcmp(input, "[game]")) { //začátek hry
            return 0;
        }
    }

    return -1;
}