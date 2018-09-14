#ifndef __CARDS_H__
#define __CARDS_H__

#include "ADTDefs.h"
#include "Vectors.h"

#define NUM_OF_CARDS 52

typedef struct Cards Cards;
typedef enum CardsSuits CardsSuits;
typedef enum CardsRank CardsRank;
/**
 * @brief Cards Create
 * 		create the cards and initialize the pararmeters.
 * @param[in]		number of cards
 * @return pointer to cards
 */
Cards* CardsCreate(int _nOfCards);

/**
 * @brief Cards Destroy
 * 		destroy the cards.
 * @param[in]		pointer to cards
 * @return 	void
 */
Cards* CardsDestroy(Cards* _cards);

/**
 * @brief Cards Get Suit
 * 		give the suit base on the card id.
 * @param[in]	card id	
 * @return 	card suit
 */
CardsSuits CardsGetSuit(int _cardId);

/**
 * @brief Cards Get Rank
 * 		give the RANK base on the card id.
 * @param[in]	card id	
 * @return 	card rank
 */
CardsRank CardsGetRank(int _cardId);

/**
 * @brief Cards Get Id
 * 		give the id base on the card suit and rank.
 * @param[in]	card suit
 * @param[in]	card rank	
 * @return 	card id
 */
int CardsGetId(int _suit, int _rank);

/**
 * @brief Printout the contents of the cards - for debugging and testing purposes
 * @param[in] pointer to cards
 */
void CardsPrint(Cards* _cards);

/**
 * @brief Printout the contents of the cards hand - for debugging and testing purposes
 * @param[in] card suit
 * @param[in] pointer to vector cards
 */
void CardsHandPrint(CardsSuits _suit, Vector* _cards);

/**
 * @brief Printout the contents of the trick cards - for debugging and testing purposes
 * @param[in]  integer array of the tricks table 
 */
void CardsTrickPrint(int* _table);

#endif /*__CARDS_H__*/




