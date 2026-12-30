#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "minimax.h"
#include "game.h"

positionsT *initPositions() {
    positionsT *temp = malloc(sizeof(positionsT));

    if (!temp) {
        return NULL;
    }

    temp->next = NULL;

    return temp;
}

void freePositions(positionsT *p) {
    positionsT *next;

    while (p) {
        next = p->next;
        free(p);
        p = next;
    }
}

/**
 * @brief zahraje tah na kopii plochy a ohodnotí výslednou pozici
 *
 * @param[in]   b       odkaz na hrací plochu (nezmění se)
 * @param[in]   p       tah, který se má vyzkoušet
 * @param[in]   depth   kolik tahů dopředu se má po tomto tahu ještě hledat
 * @param[in]   pieces  kdo hraje tento tah (bílé => 0, černé => 1)
 * @param[in]   draw    počet tahů bez pokroku před tímto tahem
 * @param[in]   alpha   nejlepší hodnota, kterou už má zajištěnou bílý
 * @param[in]   beta    nejlepší hodnota, kterou už má zajištěnou černý
 *
 * @retval  EVAL_ERROR  nepodařilo se alokovat paměť
 * @return  ohodnocení pozice po tahu
 */
int evalMove(board *b, positionsT *p, int depth, int pieces, int draw, int alpha, int beta) {
    board *nb = copyBoard(b);   /*kopie plochy, na které se tah zahraje*/
    int eval;                   /*ohodnocení pozice*/

    if (!nb) {  /*nepodařilo se zkopírovat plochu*/
        return EVAL_ERROR;
    }

    move(nb, pieces, p->from, p->to, &draw);
    eval = minimax(nb, depth, !pieces, draw, alpha, beta);
    freeBoard(nb);

    return eval;
}

int minimax(board *b, int depth, int pieces, int draw, int alpha, int beta) {
    int eval = pieces ? EVAL_WIN : -EVAL_WIN;   /*ohodnocení všech tahů (začíná se nejhorší pozicí)*/
    int newEval;                                /*ohodnocení právě zkoušeného tahu*/
    positionsT *list;                           /*všechny možné tahy*/
    positionsT *p;                              /*právě zkoušený tah*/

    if (checkNoMoves(b, !pieces)) {    /*hráč na tahu nemá kámen nebo tah => vyhrál*/
        return pieces ? -EVAL_WIN : EVAL_WIN;
    }

    if (draw >= DRAW_LIMIT(b->size)) {    /*remíza*/
        return 0;
    }

    if (!depth) {   /*ohodnocení pozice*/
        return evalPosition(b);
    }

    if (!getAllPositions(b, pieces, &list)) {   /*vytvoří list všech možných tahů*/
        return EVAL_ERROR;
    }

    for (p = list; p; p = p->next) {    /*jednotlivé tahy*/
        newEval = evalMove(b, p, depth - 1, pieces, draw, alpha, beta);

        if (newEval == EVAL_ERROR) {
            eval = EVAL_ERROR;
            break;
        }

        if (pieces) {   /*černý minimalizuje*/
            if (newEval < eval) {   /*nový nejlepší tah pozice*/
                eval = newEval;
            }
            if (eval < beta) {  /*celkově nejlepší tah*/
                beta = eval;
            }
        }
        else {  /*bílý maximalizuje*/
            if (newEval > eval) {   /*nový nejlepší tah pozice*/
                eval = newEval;
            }
            if (eval > alpha) { /*celkově nejlepší tah*/
                alpha = eval;
            }
        }

        if (alpha >= beta) {    /*další pozice nemá cenu hodnotit*/
            break;
        }
    }

    freePositions(list);

    return eval;
}

int bestMove(board *b, int depth, int pieces, int draw, int from[], int to[]) {
    int alpha = -EVAL_WIN - 1;  /*nejlepší možný tah pro bílého (začíná na horší než nejhorší pro bílého)*/
    int beta = EVAL_WIN + 1;    /*nejlepší možný tah pro černého (začíná na horší než nejhorší pro černého)*/
    int eval;                   /*ohodnocení právě zkoušeného tahu*/
    positionsT *list;           /*všechny možné tahy*/
    positionsT *p;              /*právě zkoušený tah*/
    positionsT *best;           /*zatím nejlepší tah*/

    if (!getAllPositions(b, pieces, &list) || !list) {
        return 0;
    }

    best = list;    /*pro hloubku 0 se bere rovnou první tah*/

    for (p = list; depth > 0 && p; p = p->next) {   /*jednotlivé možné tahy*/
        eval = evalMove(b, p, depth - 1, pieces, draw, alpha, beta);

        if (eval == EVAL_ERROR) {
            freePositions(list);
            return 0;
        }

        if (pieces && eval < beta) {
            beta = eval;
            best = p;
        }
        else if (!pieces && eval > alpha) {
            alpha = eval;
            best = p;
        }
    }

    /*nahrání nejlepších tahů*/
    memcpy(from, best->from, sizeof(best->from));
    memcpy(to, best->to, sizeof(best->to));

    freePositions(list);

    return 1;
}

int evalPosition(board *b) {
    int r, c;       /*řádek a sloupec pro cykly*/
    int eval = 0;   /*ohodnocení pozice*/
    field p;        /*právě prohledávané políčko*/

    for (r = 0; r < b->size; r++) {
        for (c = 0; c < b->size; c++) {
            p = *cell(b, r, c);

            if (p == WHITE || p == WHITE_QUEEN) {   /*na políčku je bílý kámen*/
                eval--;
            }
            else if (p == BLACK || p == BLACK_QUEEN) {  /*na políčku je černý kámen*/
                eval++;
            }
        }
    }

    return eval;
}

int getAllPositions(board *b, int pieces, positionsT **list) {
    field man = pieces ? BLACK : WHITE;                 /*normální kámen daného hráče*/
    field queen = pieces ? BLACK_QUEEN : WHITE_QUEEN;   /*dáma daného hráče*/
    int queenTake = queenCanTake(b, queen);             /*musí brát dámou*/
    int manTake = !queenTake && canTake(b, man);        /*musí brát kamenem*/
    int step = pieces ? -1 : 1;                         /*směr procházení plochy (černý pozpátku)*/
    int cells = b->size * b->size;                      /*počet políček na hrací ploše*/
    int k, i, j;                                        /*pomocné proměnné pro cykly*/
    int index;                                          /*pomocná proměnná pro správný směr procházení*/
    int dist;                                           /*horizontální vzdálenost od místa figurky (na každé řádce jsou 2 potenciální místa, kam může figurka jít)*/
    int ok;                                             /*možný tah*/
    int from[2];                                        /*odkud figurka jde*/
    int to[2];                                          /*kam figurka jde*/
    field piece;                                        /*co je na daném políčku*/
    positionsT **tail = list;                           /*kam se připojí další tah*/

    *list = NULL;

    for (k = 0; k < cells; k++) {   /*každé políčko plochy*/
        index = pieces ? cells - 1 - k : k; /*bílé jdou odshora, černé odspoda*/

        /*získání řádku a sloupce daného políčka*/
        from[0] = index / b->size;
        from[1] = index % b->size;

        piece = *cell(b, from[0], from[1]);

        if (piece != man && piece != queen) {   /*nejedná se o figuky daného hráče*/
            continue;
        }

        for (i = 0; i < b->size; i++) { /*cílové řádky*/
            to[0] = pieces ? b->size - 1 - i : i;

            dist = abs(to[0] - from[0]);
            if (!dist) {    /*řádek na kterém se kámen nachází je přeskočen*/
                continue;
            }

            for (j = -1; j <= 1; j += 2) {  /*dvě políčka v řádku*/
                to[1] = from[1] + j * step * dist;

                if (!cell(b, to[0], to[1]) || *cell(b, to[0], to[1]) != EMPTY) {    /*mimo plochu nebo neprázdné políčko*/
                    continue;
                }

                if (queenTake) {    /*může vzít nějaká dáma*/
                    ok = isQueenTake(b, from, to, queen, NULL);
                }
                else if (manTake) { /*může vzít nějaký kámen*/
                    ok = isTake(b, from, to, man);
                }
                else if (piece == queen) {  /*pokud se jedná o dámu*/
                    ok = isPathClear(b, from, to);
                }
                else {  /*kámen o jedno pole vpřed*/
                    ok = to[0] - from[0] == -step;
                }

                if (!ok) {  /*neplatný tah*/
                    continue;
                }

                *tail = initPositions();
                if (!*tail) {   /*uvolňování*/
                    freePositions(*list);
                    *list = NULL;
                    return 0;
                }
                memcpy((*tail)->from, from, sizeof(from));
                memcpy((*tail)->to, to, sizeof(to));
                tail = &(*tail)->next;
            }
        }
    }

    return 1;
}
