#ifndef __GAME__
#define __GAME__

#define BUFFER_SIZE 20      //max velikost uživatelského vstupu
#define PLAYER_HUMAN 0      //identifikátor hráče s bílými
#define PLAYER_MINIMAX 1    //identifikátor minimaxu s bílými
#define WHITE_PIECES 0      //identifikátor bílých kamenů
#define BLACK_PIECES 1      //identifikátor černých kamenů

#define DEFAULT_DEPTH 3     //základní hloubka minimaxu
#define DEFAULT_SIZE 8      //základní velikost hrací plochy

typedef enum {  //hodnoty buňky
    EMPTY = 0,  //prázdná buňka
    WHITE_CELL, //bílá buňka (nemůže na ní žádný kámen dostat)
    WHITE,      //buňka s bílým kamenem
    BLACK,      //buňka s černým kamenem
    WHITE_QUEEN,//buňka s bílou dámou
    BLACK_QUEEN //buňka s černou dámou
} field;

typedef struct {//hrací plocha
    int size;   //velikost plochy
    field *c;   //všechny buňky
} board;


/**
 * @brief vrátí ukazatel na buňku hrací plochy
 * 
 * @param[in]   b       hrací plocha
 * @param[in]   r       řádek (0 => horní okraj)
 * @param[in]   c       sloupec (0 => levý okraj)
 * 
 * @return  ukazatel na buňku (lze přes něj číst i zapisovat)
 */
field *cell(board *b, int r, int c);

/**
 * @brief vytvoří hrací plochu a rozestaví kameny do počáteční pozice
 * 
 * @param[in]   size    velikost plochy (sudé číslo v rozsahu <4, 26>)
 * 
 * @retval  NULL    nepodařilo se alokovat paměť
 * @return  ukazatel na vytvořenou hrací plochu
 */
board *initBoard(int size);

/**
 * @brief vypíše hrací plochu do konzole
 * 
 * @param[in]   b   hrací plocha
 */
void printBoard(board *b);

/**
 * @brief uvolňuje paměť po hracím poli
 * 
 * @param[in]   b   hrací plocha
 */
void freeBoard(board *b);

/**
 * @brief zpracovává tah
 * 
 * @param[in]   who     kdo je na tahu (hráč => 0, minimax => 1)
 * @param[in]   pieces  jaké figurky hrají (bílé => 0, černé => 1)
 * @param[in]   b       odkaz na hrací plochu
 * @param[out]  out     číslo indikující jak tah dopadl (0 => použito "quit", 1 => chybný příkaz, 2 => použito "save", pokračuje stejný hráč, 3 => vše ok)
 */
void play(int who, int pieces, board *b, int *out, char *command);

#endif