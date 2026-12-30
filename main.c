#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "commands.h"
#include "errors.h"
#include "game.h"
#include "files.h"
#include "minimax.h"

/*možnosti konce hry*/
#define GAME_RUNNING    0   /*hra stále běží*/
#define GAME_QUIT       1   /*byl použit příkaz "quit"*/
#define GAME_WIN        2   /*vyhrál jeden z hráčů*/
#define GAME_DRAW       3   /*nastala remíza*/

int main(int argc, char *argv[]) {
    int pieces[] = {PLAYER_UNCHANGED, PLAYER_UNCHANGED};    /*kdo má jaké figurky (pozice 0: bílé figurky, 1: černé figurky) (0 => člověk, 1 => minimax)*/
    int depth[] = {DEFAULT_DEPTH, DEFAULT_DEPTH};           /*hloubka minimaxu (pozice 0: bílé figurky, 1: černé figurky)*/
    int size = SIZE_UNCHANGED;                              /*velikost hrací plochy*/
    char *outputFile = NULL;                                /*adresa výstupního souboru*/
    FILE *inputFile = NULL;                                 /*vstupní soubor*/
    FILE *outputTest;                                       /*pro kontrolu, zda se dá do výstupního souboru zapisovat*/
    int from[2], to[2];                                     /*tah vybraný minimaxem*/

    board *b;                                               /*odkaz na hrací plochu*/
    commandsT *c;                                           /*odkaz na list příkazů (pro ukládání do souboru)*/

    int i;
    int commandNum = 0;                                     /*číslo přečteného commandu*/
    char *param;                                            /*parametr příkazu*/
    int paramError = 0;                                     /*číslo příkazu s chybným parametrem (0 => bez chyby)*/
    int fileError = -1;                                     /*errory z input souboru*/
    int fileLineEnd;                                        /*konec řádky při načítání souboru*/
    int onMove = 0;                                         /*kdo je na tahu (0 => bílý, 1 => černý)*/
    int playOut;                                            /*výstupní hodnota po tahu (vysvětleno v game.h)*/
    char command[BUFFER_SIZE];                              /*input příkazu od uživatele (také pro zapisování příkazů do souboru)*/
    int gameEnd = GAME_RUNNING;                             /*konec programu*/
    int drawMoves = 0;                                      /*počet pohybů bez proměny v dámu nebo braní*/
    int maxDrawMoves;                                       /*po tomto počtu tahů bez proměny v dámu nebo braní je hra remíza*/
    unsigned char *ci;                                      /*pomocná proměnná pro přepsaní řetězce na malá písmena*/

    for (i = 1; i < argc; i++) {
        if (!strncmp(argv[i], "-", 1)) {    /*zpracování příkazů*/
            commandNum = evalCommand(argv[i] + 1);
            if (!commandNum) {  /*neexistující příkaz se přeskočí*/
                continue;
            }

            if (i + 1 >= argc) {    /*pokud není k příkazu parametr*/
                if (inputFile) {
                    fclose(inputFile);
                }
                return paramsError(commandNum);
            }

            param = argv[++i];

            if (commandNum != CMD_OUTPUT && commandNum != CMD_INPUT) {   /*cesta k souboru je case-sensitive*/
                for (ci = (unsigned char *)param; *ci; ++ci) {  /*case-insensitive*/
                    *ci = (unsigned char)tolower(*ci);
                }
            }

            switch (commandNum) {   /*zpracování parametrů příkazů*/
                case CMD_PW: /*pw*/
                    if (!parsePlayer(param, &pieces[0], &depth[0])) {
                        paramError = commandNum;
                    }
                    break;
                case CMD_PB: /*pb*/
                    if (!parsePlayer(param, &pieces[1], &depth[1])) {
                        paramError = commandNum;
                    }
                    break;
                case CMD_SIZE: /*size*/
                    if (!parseSize(param, &size)) {
                        paramError = commandNum;
                    }
                    break;
                case CMD_OUTPUT: /*o*/
                    outputTest = fopen(param, "ab");
                    if (!outputTest) {  /*nastala chyba*/
                        paramError = commandNum;
                        break;
                    }
                    fclose(outputTest);
                    outputFile = param;
                    break;
                case CMD_INPUT: /*i*/
                    if (inputFile) {    /*-i bylo zadáno vícekrát, platí poslední*/
                        fclose(inputFile);
                    }
                    inputFile = fopen(param, "rb");
                    if (!inputFile) {
                        paramError = commandNum;
                    }
                    break;
            }

            if (paramError) {   /*chybný parametr*/
                if (inputFile) {
                    fclose(inputFile);
                }
                return paramsError(paramError);
            }
        }
    }

    /*parametry ze souboru*/
    if (inputFile) {
        fileError = readFileParams(inputFile, pieces, depth, &size);

        if (fileError > 0) {
            fclose(inputFile);
            return paramsError(fileError);
        }
    }

    if (pieces[0] == PLAYER_UNCHANGED) {
        pieces[0] = DEFAULT_PLAYER;
    }
    if (pieces[1] == PLAYER_UNCHANGED) {
        pieces[1] = DEFAULT_PLAYER;
    }
    if (size == SIZE_UNCHANGED) {
        size = DEFAULT_SIZE;
    }

    /*vytvoření plochy a listu commandů*/
    b = initBoard(size);

    if (!b) {
        printf("Failed to create board\n");
        if (inputFile) {
            fclose(inputFile);
        }
        return EXIT_OTHER;
    }

    c = initCommands();

    if (!c) {
        printf("Failed to create command list\n");
        if (inputFile) {
            fclose(inputFile);
        }
        freeBoard(b);
        return EXIT_OTHER;
    }

    maxDrawMoves = DRAW_LIMIT(size);

    /*nahrání tahů ze souboru*/
    if (fileError == 0) {   /*v souboru je [game]*/
        while (fgets(command, BUFFER_SIZE, inputFile)) {
            fileLineEnd = strcspn(command, "\n\r");
            command[fileLineEnd] = '\0';

            for (ci = (unsigned char *)command; *ci; ++ci) {  /*case-insensitive*/
                *ci = (unsigned char)tolower(*ci);
            }

            play(onMove, b, command, &playOut, &drawMoves);

            if (playOut == PLAY_QUIT) { /*příkaz "quit"*/
                gameEnd = GAME_QUIT;
                break;
            }
            else if (playOut == PLAY_INVALID) {    /*neplatný příkaz*/
                fclose(inputFile);
                freeBoard(b);
                freeCommands(c);
                return paramsError(CMD_MOVE);
            }
            else if (playOut == PLAY_SAVE) {    /*příkaz "save"*/
                if (!saveFile(c, outputFile, pieces, size, depth)) {
                    fclose(inputFile);
                    freeBoard(b);
                    freeCommands(c);
                    return paramsError(CMD_OUTPUT);
                }
                continue;
            }
            else {  /*příkazy pohybů*/
                addCommand(c, command);
            }

            if (checkWin(b, onMove) || checkNoMoves(b, onMove)) {  /*soupeř nemá kámen, nebo tah*/
                gameEnd = GAME_WIN;
                break;
            }
            else if (drawMoves >= maxDrawMoves) {   /*překročení počtu tahů bez braní, nebo proměny*/
                gameEnd = GAME_DRAW;
                break;
            }

            onMove = !onMove;
        }

    }

    if (inputFile) {
        fclose(inputFile);
    }

    printBoard(b);

    while (gameEnd == GAME_RUNNING) { /*1 cyklus = 1 tah*/
        if (pieces[onMove] == PLAYER_HUMAN) {  /*hraje člověk*/
            printCommandLine(PLAYER_HUMAN, onMove);

            if (!readCommand(command)) {
                break;
            }

            play(onMove, b, command, &playOut, &drawMoves);

            if (playOut == PLAY_QUIT) { /*příkaz "quit"*/
                gameEnd = GAME_QUIT;
                break;
            }
            else if (playOut == PLAY_INVALID) {    /*neplatný příkaz*/
                printf("Invalid move!\n");
                continue;
            }
            else if (playOut == PLAY_SAVE) {    /*příkaz "save"*/
                if (!saveFile(c, outputFile, pieces, size, depth)) {
                    paramsError(CMD_OUTPUT);
                }
                continue;
            }
            else {  /*příkazy pohybů*/
                addCommand(c, command);
            }
        }
        else {  /*hraje minimax*/
            printCommandLine(PLAYER_MINIMAX, onMove);

            if (!bestMove(b, depth[onMove], onMove, drawMoves, from, to)) {
                printf("\nFailed to find minimax move\n");
                freeBoard(b);
                freeCommands(c);
                return EXIT_OTHER;
            }

            moveToCommand(b, from, to, command);
            printf("%s\n", command);

            move(b, onMove, from, to, &drawMoves);
            addCommand(c, command);
        }

        printBoard(b);

        if (checkWin(b, onMove) || checkNoMoves(b, onMove)) {  /*soupeř nemá kámen, nebo tah*/
            gameEnd = GAME_WIN;
            break;
        }
        else if (drawMoves >= maxDrawMoves) {   /*překročení počtu tahů bez braní, nebo proměny*/
            gameEnd = GAME_DRAW;
            break;
        }

        onMove = !onMove;
    }

    if (gameEnd == GAME_WIN || gameEnd == GAME_DRAW) {  /*pokud je hra dohrána, uloží se*/
        saveFile(c, outputFile, pieces, size, depth);
    }

    switch (gameEnd) {   /*výpis konce programu*/
        case GAME_WIN: /*výhra*/
            printf("%s wins!\n", onMove ? "White" : "Black");
            break;  
        case GAME_DRAW: /*remíza*/
            printf("Draw!\n");
            break;
    }

    /*úklid*/

    freeBoard(b);
    freeCommands(c);

    return EXIT_SUCCESS;
}
