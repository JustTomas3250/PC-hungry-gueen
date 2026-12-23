#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "files.h"
#include "game.h"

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