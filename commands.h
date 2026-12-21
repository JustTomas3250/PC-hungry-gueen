#ifndef __COMMANDS__
#define __COMMANDS__

/**
 * @brief zpracuje vstupní příkazy
 * 
 * @param[in]   c       přečtený string (pouze příkaz bez "-")
 * 
 * @retval  0   chyba, neexistující příkaz
 * @retval  1   příkaz -pw
 * @retval  2   příkaz -pb
 * @retval  3   příkaz -size
 * @retval  4   příkaz -o
 * @retval  5   příkaz -i
 */
int evalCommand(char *c);

/**
 * @brief přiřadí hráče k barvě figurek, případně nastaví depth
 * 
 * @param[in]   p       string parametru
 * @param[in]   black   o jaké figurky se jedná (0 => white, 1 => black)
 * @param[out]  type    kdo má dané figurky
 * @param[out]  depth   sem se uloží hloubka minimaxu
 * 
 * @retval  0   chybně zadané parametry
 * @retval  1   vše proběhlo správně
 */
int parsePlayer(char *p, int black, int *type, int *depth);

/**
 * @brief zkontroluje a nastaví velikost pole
 * 
 * @param[in]   p       string parametru
 * @param[out]  size    sem se vloží velikost pole
 * 
 * @retval  0   chybně zadaný parametr (není číslo, nebo není v rozsahu <4, 26>)
 * @retval  1   vše proběhlo správně
 */
int parseSize(char *p, int *size);

#endif
