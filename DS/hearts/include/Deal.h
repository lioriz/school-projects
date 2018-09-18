#ifndef __DEAL_H__
#define __DEAL_H__

#include "Players.h"



typedef struct Deal Deal;

typedef enum {/*excange mode for the three cards at the beginning of each deal*/
					xm_left = 0,
					xm_right,
					xm_front,
					xm_none,
					xm_num
} ExchangeMode;

/**
 * @brief Deal Create
 * 		The function create the deal and initialize the pararmeters.
 * @param[in]		Pointer to players
 * @return 			Pointer to deal
 * @retval  		NULL on fail
 */
Deal* DealCreate(Player** _players);

/**
 * @brief Deal Destroy
 * 		The function destroy the deal 
 * @param[in]		Pointer to deal
 * @return 			Void
 */
void DealDestroy(Deal* _deal);

/**
 * @brief Deal Deal
 * 		The function deal the cards to the players.
 * @param[in]		deck.
 * @return 			ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, deck/deal not initilized
 */
ADTErr DealDeal(Deal* _deal, Deck* _deck);

/**
 * @brief Deal play
 * 		The function start the round and play 13 tricks.
 *		the function exchange the cards at the beginning of the round.
 *		the function decide who is the winner in every trick and who will start on the next round.
 * @param[in]		exchange mode.
 * @param[in]		game score.
 * @return ERR_OK on success
 */
ADTErr DealPlay(Deal* _deal, ExchangeMode _mode, int* _score[NUM_OF_PLAYERS]);


#endif /*__DEAL_H__*/
