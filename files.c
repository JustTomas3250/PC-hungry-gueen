#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "files.h"
#include "game.h"
#include "commands.h"
#include "errors.h"

commandsT *initCommands() {
    commandsT *temp = malloc(sizeof(commandsT));

    if (!temp) {
        return NULL;
    }

    temp->value = NULL;
    temp->next = NULL;

    return temp;
}

int addCommand(commandsT *c, char *value) {
    commandsT *temp = initCommands();

    if (!temp) {
        return 0;
    }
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

void freeCommands(commandsT *c) {
    commandsT *next;

    while (c) {
        next = c->next;
        free(c->value);
        free(c);
        c = next;
    }
}

int saveFile(commandsT *c, char *name, int pieces[], int size, int depth[]) {
    char *pwpb[] = {"pw", "pb"};    /*jména příkazů pw a pb pro zjednodušení*/
    int i;                          /*pomocná proměnná pro cykly*/
    int ok;                         /*zda zapisování proběhlo dobře*/
    FILE *f;                        /*soubor, do kterého se bude zapisovat*/

    if (!name) {    /*nebyl zadán parametr -o*/
        return 0;
    }

    f = fopen(name, "wb");

    if (!f) {   /*soubor se nemohl vytvořit*/
        return 0;
    }

    for (i = 0; i < 2; i++) {   /*příkazy pw a pb*/
        if (!pieces[i]) {
            fprintf(f, "[%s human]\n", pwpb[i]);
        }
        else {
            fprintf(f, "[%s minimax,%d]\n", pwpb[i], depth[i]);
        }
    }

    fprintf(f, "[size %d]\n[game]\n", size);    /*velikost pole a příkaz [game]*/

    for (c = c->next; c; c = c->next) { /*jednotlivé tahy*/
        fprintf(f, "%s\n", c->value);
    }

    ok = !ferror(f);
    if (fclose(f) != 0) {
        ok = 0;
    }

    return ok;
}

int readFileParams(FILE *f, int pieces[], int depth[], int *size) {
    char input[BUFFER_SIZE];    /*řádek souboru*/
    int end;                    /*poslední znak přečteného řádku*/
    int temp;                   /*pomocná proměnná pro zpracovaná data*/
    int tempDepth;              /*hloubka přečtená ze souboru*/
    unsigned char *ci;          /*pomocná proměnná pro přepsaní řetězce na malá písmena*/

    while (fgets(input, BUFFER_SIZE, f)) {  /*čtení řádek po řádku*/
        end = strcspn(input, "\n\r");
        input[end] = '\0';

        for (ci = (unsigned char *)input; *ci; ++ci) {  /*case-insensitive*/
            *ci = (unsigned char)tolower(*ci);
        }

        if (end == 0 || input[end - 1] != ']') {    /*prázdný řádek, nebo příkaz nekončí ']'*/
            continue;
        }

        tempDepth = DEFAULT_DEPTH;

        if (!strncmp(input, "[pw ", 4)) { /*pw*/
            input[end - 1] = '\0';

            if (!parsePlayer(input + 4, &temp, &tempDepth)) {
                return CMD_PW;
            }

            if (pieces[0] == PLAYER_UNCHANGED) {   /*nezměnily to parametry*/
                pieces[0] = temp;
                depth[0] = tempDepth;
            }
            continue;
        }

        if (!strncmp(input, "[pb ", 4)) { /*pb*/
            input[end - 1] = '\0';

            if (!parsePlayer(input + 4, &temp, &tempDepth)) {
                return CMD_PB;
            }

            if (pieces[1] == PLAYER_UNCHANGED) {
                pieces[1] = temp;
                depth[1] = tempDepth;
            }
            continue;
        }

        if (!strncmp(input, "[size ", 6)) {   /*size*/
            input[end - 1] = '\0';

            if (!parseSize(input + 6, &temp)) {
                return CMD_SIZE;
            }

            if (*size == SIZE_UNCHANGED) {
                *size = temp;
            }
            continue;
        }

        if (!strcmp(input, "[game]")) { /*začátek hry*/
            return 0;
        }
    }

    return ferror(f) ? CMD_INPUT : -1;  /*soubor se nedá číst (např. je to složka), nebo v něm není [game]*/
}
