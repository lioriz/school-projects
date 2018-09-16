#ifndef __GAME_H__
#define __GAME_H__

#include "Deal.h"

typedef struct Game Game;
/**
 * @brief Game Create
 * 		The function create the game and initialize the pararmeters.
 * @param[in]		Void
 * @return 			Pointer to game
 * @retval  		NULL on fail
 */
Game* GameCreate(void);
/**
 * @brief Game Destroy
 * 		The function destroy the game.
 * @param[in]		Pointer to game 
 * @return 			Void
 */
void GameDestroy(Game* _game);
/**
 * @brief Game Play
 * 		The function start the game, create the deck, shaffle the cards, call the deal,
 *		decide the exchange mode.
 * @param[in]		Pointer to game 
 * @return 			ERR_OK on success
 * @retval  		ERR_NOT_INITIALIZED error, game not initialize
 * @retval  		ERR_ALLOCATION_FAILED error, deal/deck allocation fail
 */
ADTErr GamePlay(Game* _game);

#endif /*__GAME_H__*/
