#ifndef __FILES__
#define __FILES__

#include <stdio.h>

typedef struct commands {   /*list příkazů pro ukládání*/
    char *value;            /*hodnota příkazu*/
    struct commands *next;  /*další příkaz*/
} commandsT;

/**
 * @brief vytvoření listu příkazů
 * 
 * @retval  NULL    nepodařilo se alokovat paměť
 * @return  ukazatel na vytvořený list příkazů
 */
commandsT *initCommands();

/**
 * @brief přidání příkazu do listu
 * 
 * @param[in]   c       ukazatel na list
 * @param[in]   value   string příkazu, který přidáváme
 * 
 * @retval  0   přidání se nezdařilo
 * @retval  1   přidání se povedlo
 */
int addCommand(commandsT *c, char *value);

/**
 * @brief uvolnění paměti po listu příkazů
 * 
 * @param[in]   c   odkaz na list příkazů
 */
void freeCommands(commandsT *c);

/**
 * @brief vytvoření souboru podle dané struktury
 * 
 * @param[in]   c       odkaz na list příkazů
 * @param[in]   name    cesta k souboru, do kterého se zapisuje
 * @param[in]   pieces  kdo hraje za které figurky (pozice 0: bílý, 1: černý) (0 => člověk, 1 => minimax)
 * @param[in]   size    velikost hrací plochy
 * @param[in]   depth   hloubka minimaxu (pozice 0: bílé figurky, 1: černé figurky)
 * 
 * @retval  0   zapsání se nepodařilo
 * @retval  1   vše ok
 */
int saveFile(commandsT *c, char *name, int pieces[], int size, int depth[]);

/**
 * @brief nahrání parametrů ze souboru
 * 
 * @param[in]       f       otevřený soubor, ze kterého se čte
 * @param[in,out]   pieces  kdo hraje za které figurky (pozice 0: bílý, 1: černý) (0 => člověk, 1 => minimax)
 * @param[in,out]   depth   hloubka minimaxu  (pozice 0: bílé figurky, 1: černé figurky)
 * @param[in,out]   size    velikost hrací plochy
 * 
 * @retval  -1  v souboru není [game]
 * @retval  0   vše ok
 * @retval  >0  číslo chyby pro paramsError()
 */
int readFileParams(FILE *f, int pieces[], int depth[], int *size);

#endif
