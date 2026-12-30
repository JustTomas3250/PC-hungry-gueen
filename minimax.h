#ifndef __MINIMAX__
#define __MINIMAX__

#include "game.h"

#define EVAL_WIN 1000       /*ohodnocení výhry bílého (výhra černého je záporná)*/
#define EVAL_ERROR 2000     /*nepodařilo se alokovat paměť (mimo rozsah hodnocení)*/

typedef struct positions {  /*list možných tahů*/
    int from[2];            /*odkud se táhne (řádek, sloupec)*/
    int to[2];              /*kam se táhne (řádek, sloupec)*/
    struct positions *next; /*další tah*/
} positions_t;

/**
 * @brief vytvoří jeden prvek listu tahů
 *
 * @retval  NULL    nepodařilo se alokovat paměť
 * @return  ukazatel na vytvořený prvek
 */
positions_t *initPositions();

/**
 * @brief uvolní paměť po listu tahů
 *
 * @param[in]   p   odkaz na list tahů
 */
void freePositions(positions_t *p);

/**
 * @brief ohodnotí pozici algoritmem minimax s alfa-beta prořezáváním (bílý maximalizuje, černý minimalizuje)
 *
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   depth   kolik tahů dopředu se má hledat
 * @param[in]   pieces  kdo je na tahu (bílé => 0, černé => 1)
 * @param[in]   draw    počet tahů bez braní, nebo proměny v dámu
 * @param[in]   alpha   nejlepší hodnota, kterou už má zajištěnou bílý
 * @param[in]   beta    nejlepší hodnota, kterou už má zajištěnou černý
 *
 * @retval  EVAL_ERROR  nepodařilo se alokovat paměť
 * @return  ohodnocení pozice
 */
int minimax(board *b, int depth, int pieces, int draw, int alpha, int beta);

/**
 * @brief najde nejlepší tah hráče (při shodě ohodnocení první podle správného pořadí)
 *
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   depth   hloubka minimaxu (0 => první možný tah)
 * @param[in]   pieces  kdo je na tahu (bílé => 0, černé => 1)
 * @param[in]   draw    počet tahů bez braní, nebo proměny v dámu
 * @param[out]  from    odkud se má táhnout
 * @param[out]  to      kam se má táhnout
 *
 * @retval  0   neexistuje žádný tah, nebo se nepodařilo alokovat paměť
 * @retval  1   vše ok
 */
int bestMove(board *b, int depth, int pieces, int draw, int from[], int to[]);

/**
 * @brief ohodnotí pozici podle počtu figurek
 *
 * @param[in]   b   odkaz na hrací plochu
 *
 * @return  počet černých figurek - počet bílých figurek
 */
int evalPosition(board *b);

/**
 * @brief najde všechny možné tahy hráče ve správném pořádí
 *
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   pieces  kdo je na tahu (bílé => 0, černé => 1)
 * @param[out]  list    sem se uloží list tahů (NULL, pokud žádný neexistuje)
 *
 * @retval  0   nepodařilo se alokovat paměť
 * @retval  1   vše ok
 */
int getAllPositions(board *b, int pieces, positions_t **list);

#endif