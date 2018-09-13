#ifndef __GAME_H__
#define __GAME_H__

#include "Deal.h"

typedef struct Game Game;
/**
 * @brief Game Create
 * 		create the game and initialize the pararmeters.
 * @param[in]		void
 * @return pointer to game
 */
Game* GameCreate(void);
/**
 * @brief Game Destroy
 * 		destroy the game.
 * @param[in]		pointer to game 
 * @return void
 */
void GameDestroy(Game* _game);
/**
 * @brief Game Play
 * 		start the game, create the deck, shaffle the cards, call the deal, decide the exchange
 *		mode.
 * @param[in]		pointer to game 
 * @return ERR_OK on success
 */
ADTErr GamePlay(*Game _game);

#endif /*__GAME_H__*/
