#ifndef __GAME__
#define __GAME__

#define BUFFER_SIZE         20                      /*max velikost uživatelského vstupu*/
#define PLAYER_HUMAN        0                       /*identifikátor hráče s bílými*/
#define PLAYER_MINIMAX      1                       /*identifikátor minimaxu s bílými*/
#define DRAW_LIMIT(size)    (2 * (size) * (size))   /*limit tahů pro remízu*/

/*základní hodnoty parametrů*/
#define DEFAULT_DEPTH       3                       /*základní hloubka minimaxu*/
#define DEFAULT_PLAYER      0                       /*základní hráč*/
#define DEFAULT_SIZE        8                       /*základní velikost hrací plochy*/
#define PLAYER_UNCHANGED    -1                      /*dokud se hráč nezmění (pak se změní na DEFAULT_PLAYER)*/
#define SIZE_UNCHANGED      -1                      /*dokud se velikost pole nezmění (pak se změní na DEFAULT_SIZE)*/

/*návratové hodnoty funkce play*/
#define PLAY_QUIT           0                       /*použit příkaz "quit"*/
#define PLAY_INVALID        1                       /*neznámý příkaz (nebo špatně zahrán pohyb)*/
#define PLAY_SAVE           2                       /*použit příkaz "save"*/
#define PLAY_OK             3                       /*vše proběhlo v pořádku*/

/*přijímané hodnoty funkce makeMove*/
#define CAPTURE_NONE        0                       /*pohyb je bez braní*/
#define CAPTURE_MAN         1                       /*braní provádí kámen*/
#define CAPTURE_QUEEN       2                       /*braní provádí dáma*/

typedef enum {  /*hodnoty buňky*/
    EMPTY = 0,  /*prázdná buňka*/
    WHITE_CELL, /*bílá buňka (nemůže na ní žádný kámen dostat)*/
    WHITE,      /*buňka s bílým kamenem*/
    BLACK,      /*buňka s černým kamenem*/
    WHITE_QUEEN,/*buňka s bílou dámou*/
    BLACK_QUEEN /*buňka s černou dámou*/
} field;

typedef struct {/*hrací plocha*/
    int size;   /*velikost plochy*/
    field *c;   /*všechny buňky*/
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
 * @brief zkopíruje hrací plochu do nové instance
 * 
 * @param[in]   b   odkaz na původní hrací plochu
 * 
 * @retval  NULL    nepodařilo se alokovat paměť
 * @return  ukazatel na zkopírovanou hrací plochu
 */
board *copyBoard(board *b);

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
 * @brief vypisuje začátek řádky příkazu (např. (white:human)> )
 * 
 * @param[in]   who kdo hraje (člověk => 0, minimax => 1)
 * @param[in]   pieces  jaké má figurky (bílé => 0, černé => 1)
 */
void printCommandLine(int who, int pieces);

/**
 * @brief čte, co zadal člověk za příkaz
 * 
 * @param[out]  command upravený string toho, co uživatel napsal
 * 
 * @retval  0   čtení příkazové řádky se nezdařilo
 * @retval  1   vše ok
 */
int readCommand(char *command);

/**
 * @brief kontroluje, zda pohyb je braní
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   from    kde původně figurka byla
 * @param[in]   to      kde figurka bude po pohybu
 * @param[in]   piece   barva hráče, který je na tahu
 * 
 * @retval  0   tah není braní
 * @retval  1   tah je braní
 */
int isTake(board *b, int from[], int to[], field piece);

/**
 * @brief kontroluje, zda když se dáma posouvá, nemá v cestě nějaké figurky
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   from    odkud se dáma posouvá
 * @param[in]   to      kam dáma chce
 * 
 * @retval  0   cesta není volná
 * @retval  1   cesta je volná
 */
int isPathClear(board *b, int from[], int to[]);

/**
 * @brief zda se jedná o braní dámou
 * 
 * @param[in]   b           odkaz na hrací plochu
 * @param[in]   from        odkud dáma jede
 * @param[in]   to          kam se dáma posouvá
 * @param[in]   queen       o jakou barvu dámy se jedná
 * @param[out]  oppPiece    pozice figurky protihráče, kterou dáma bere
 * 
 * @retval  0   toto není tah braní dámou
 * @retval  1   jedná se o tah braní dámou
 */
int isQueenTake(board *b, int from[], int to[], field queen, int oppPiece[]);

/**
 * @brief zjišťuje, zda hráčovi dámy mohou vzít nějakou figurku protihráči
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   queen   barva hráčovi figurky
 * 
 * @retval  0   žádná dáma nemá možnost cokoli vzít
 * @retval  1   existuje alespoň jeden pohyb nějakou dámou, kde dáma vezme
 */
int queenCanTake(board *b, field queen);

/**
 * @brief zjišťuje, zda může hráč vzít nějakou figurku protihráči
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   piece   barva hráče, který je na tahu
 * 
 * @retval  0   hráč nemůže vzít nic protihráči
 * @retval  1   hráč má alespoň 1 tah, kdy vezme protihráči figurku
 */
int canTake(board *b, field piece);

/**
 * @brief převede souřadnice tahu na příkaz (např. c3-b4)
 *
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   from    odkud se táhne
 * @param[in]   to      kam se táhne
 * @param[out]  command sem se příkaz zapíše (velikost alespoň BUFFER_SIZE)
 */
void moveToCommand(board *b, int from[], int to[], char *command);

/**
 * @brief zpracovává přikazy (quit, save, tah)
 * 
 * @param[in]       pieces  jaké figurky hrají (bílé => 0, černé => 1)
 * @param[in]       b       odkaz na hrací plochu
 * @param[in]       command input přikazu od uživatele
 * @param[out]      out     číslo indikující jak tah dopadl (0 => použito "quit", 1 => chybný příkaz, 2 => použito "save", pokračuje stejný hráč, 3 => vše ok)
 * @param[in,out]   draw    počet tahů bez braní, nebo proměnu v dámu
 */
void play(int pieces, board *b, char *command, int *out, int *draw);

/**
 * @brief zpracovává tahy od uživatele
 * 
 * @param[in,out]   b       odkaz na hrací plochu
 * @param[in]       command input příkazu od uživatele
 * @param[in]       pieces  jaké figurky hrají (bílé => 0, černé => 1)
 * @param[inout]    draw    počet tahů bez braní, nebo proměnu v dámu
 * 
 * @retval  0   příkaz není tah, nebo je neplatný
 * @retval  1   příkaz je správný a vykonal se
 */
int move(board *b, int pieces, int from[], int to[], int *draw);

/**
 * @brief kontroluje, zda má soupeř na desce ještě nějaké figurky
 * 
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   onMove  kdo právě zahrál tah (0 => bílý, 1 => černý)
 * 
 * @retval  0   soupeř ještě má figurky
 * @retval  1   soupeř už žádné figurky nemá (vyhrál)
 */
int checkWin(board *b, int onMove);

/**
 * @brief zjišťuje, zda soupeř nemá žádný možný tah
 *
 * @param[in]   b       odkaz na hrací plochu
 * @param[in]   onMove  kdo právě zahrál tah (0 => bílý, 1 => černý)
 * 
 * @retval  0   existuje minimálně 1 možný tah protihráče
 * @retval  1   žádný možný protihráčův pohyb neexistuje
 */
int checkNoMoves(board *b, int onMove);

#endif
