#ifndef __DECK_H__
#define __DECK_H__

#include "Cards.h"


typedef struct Deck Deck;

/**
 * @brief Deck Create
 * 		The function create the Deck and initialize the pararmeters.
 * @param[in]		_cards - Cards vector
 * @return 			Pointer to deck
 * @retval  		NULL on fail
 */
Deck* DeckCreate(Vector* _cards);

/**
 * @brief Deck Destroy
 * 		The function destroy the Deck
 * @param[in]		pointer to deck
 * @return 			void
 */
void DeckDestroy(Deck* _deck);

/**
 * @brief Deck Shuffle
 * 		The function shuffle the cards 
 * @param[in]		pointer to deck
 * @return 			ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, cards not initilized
 */
ADTErr DeckShuffle(Deck* _deck);

/**
 * @brief Printout the contents of the deck - for debugging and testing purposes
 * @param[in] 		_deck - Pointer to deck
 */
void DeckPrint(Deck* _deck);

#endif /*__DECK_H__*/
