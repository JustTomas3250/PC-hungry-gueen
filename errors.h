#ifndef __ERRORS__
#define __ERRORS__

typedef enum {          /*Návratové hodnoty programu podle chyby*/
    EXIT_PLAYER = 1,    /*-pw nebo -pb*/
    EXIT_SIZE,          /*-size*/
    EXIT_OUTPUT,        /*-o*/
    EXIT_INPUT,         /*-i*/
    EXIT_MOVE = 10,     /*neplatný tah v souboru*/
    EXIT_OTHER = 100    /*nespecifikované ukončení programu*/
} errorNums;

/**
 * @brief zpracuje errory chybných parametrů a vypíše příslušný error
 * 
 * @param[in]   c       číslo příkazu
 * 
 * @retval  -1  nedefinovaný error (nemělo by nastat)
 * @retval  1   error příkazů pw a pb
 * @retval  2   error příkazu size
 * @retval  3   error příkazu o
 * @retval  4   error příkazu i
 */
int paramsError(int c);

#endif
