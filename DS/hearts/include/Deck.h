#ifndef __DECK_H__
#define __DECK_H__

#include "Cards.h"


typedef struct Deck Deck;

/**
 * @brief Deck Create
 * 		create the Deck and initialize the pararmeters.
 * @param[in]	void
 * @return pointer to deck
 */
Deck* DeckCreate(void);

/**
 * @brief Deck Destroy
 * 		destroy the Deck
 * @param[in]	pointer to deck
 * @return void
 */
void DeckDestroy(Deck* _deck);

/**
 * @brief Deck Shuffle
 * 		Shuffle the 
 * @param[in]	pointer to deck
 * @return void
 */
ADTErr DeckShuffle(Cards* _cards);
ADTErr DeckShuffle(Cards* _cards);

#endif /*__DECK_H__*/
