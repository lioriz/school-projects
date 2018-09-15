#ifndef __DEAL_H__
#define __DEAL_H__

#include "Players.h"



typedef struct Deal Deal;

typedef enum {/*excange mode for the three cards at the beginning of each deal*/
					left,
					right,
					front,
					none
} ExchangeMode;

/**
 * @brief Deal Create
 * 		create the deal and initialize the pararmeters.
 * @param[in]		pointer to players
 * @return pointer to deal
 */
Deal* DealCreate(Player* _players);

/**
 * @brief Deal Destroy
 * 		destroy the deal 
 * @param[in]		pointer to deal
 * @return void
 */
void DealDestroy(Deal* _deal);

/**
 * @brief Deal Deal
 * 		deal the cards to the players.
 * @param[in]		deck.
 * @return ERR_OK on success
 */
ADTErr DealDeal(Deck* _deck);

/**
 * @brief Deal play
 * 		start the round and play 13 tricks.
 *		the function exchange the cards at the beginning of the round.
 *		the function decide who is the winner in every trick and who will start on the next round.
 * @param[in]		exchange mode.
 * @param[in]		game score.
 * @return ERR_OK on success
 */
ADTErr DealPlay(ExchangeMode _mode, int* _score);


#endif /*__DEAL_H__*/
