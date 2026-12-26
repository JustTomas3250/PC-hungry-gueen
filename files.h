#ifndef __FILES__
#define __FILES__

#include <stdio.h>

typedef struct commands {   //list příkazů pro ukládání
    char *value;            //hodnota příkazu
    struct commands *next;  //další příkaz
} commands_t;

/**
 * @brief vytvoření listu příkazů
 * 
 * @retval  NULL    nepodařilo se alokovat paměť
 * @return  ukazatel na vytvořený list příkazů
 */
void *initCommands();

/**
 * @brief přidání příkazu do listu
 * 
 * @param[in]   c       ukazatel na list
 * @param[in]   value   string příkazu, který přidáváme
 * 
 * @retval  0   přidání se nezdařilo
 * @retval  1   přidání se povedlo
 */
int addCommand(commands_t *c, char *value);

/**
 * @brief uvolnění paměti po listu příkazů
 * 
 * @param[in]   c   odkaz na list příkazů
 */
void freeCommands(commands_t *c);

/**
 * @brief vytvoření souboru podle dané struktury
 * 
 * @param[in]   c       odkaz na list příkazů
 * @param[in]   f       otevřený soubor, do kterého se zapisuje
 * @param[in]   white   kdo hraje za bílé (0 => člověk, 1 => minimax)
 * @param[in]   black   kdo hraje za černé (0 => člověk, 1 => minimax)
 * @param[in]   size    velikost hrací plochy
 * @param[in]   depth   hloubka minimaxu
 * 
 * @retval  0   zapsání se nepodařilo
 * @retval  1   vše ok
 */
int saveFile(commands_t *c, FILE *f, int white, int black, int size, int depth);

/**
 * @brief nahrání parametrů ze souboru
 * 
 * @param[in]   f       otevřený soubor, ze kterého se čte
 * @param[out]  white   kdo hraje za bílé (0 => člověk, 1 => minimax)
 * @param[out]  black   kdo hraje za černé (0 => člověk, 1 => minimax)
 * @param[out]  depth   hloubka minimaxu
 * @param[out]  size    velikost hrací plochy
 */
int readFileParams(FILE *f, int *white, int *black, int *depth, int *size);

#endif