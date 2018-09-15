#ifndef __CARDS_H__
#define __CARDS_H__

#include "Vector.h"

#define NUM_OF_CARDS 52

typedef struct Cards Cards;

typedef enum{
					CLUBS = 0,
					HEARTS,
					SPADES,
					DIMONDS
}CardsSuits;

typedef enum{
					TWO = 0,
					THREE,
					FOUR,
					FIVE,
					SIX,
					SEVEN,
					EIGHT,
					NINE,
					TEN,
					P,
					Q,
					K,
					A
}CardsRank;

/**
 * @brief Cards Create
 * 		The function create the cards and initialize the pararmeters.
 * @param[in]		void
 * @return  		Pointer to cards on success	
 * @retval  		NULL on fail  	
 */
Cards* CardsCreate(void);

/**
 * @brief Cards Destroy
 * 		The function destroy the cards.
 * @param[in]		_cards - Pointer to cards
 * @return 			void
 */
void CardsDestroy(Cards* _cards);

/**
 * @brief Cards Get Suit
 * 		The function give the suit base on the card id.
 * @param[in]		_cardId - The card id	
 * @return 			card suit
 * @retval  		{CLABS,HEARTS,DIMONDS,SPADES]
 */
CardsSuits CardsGetSuit(int _cardId);

/**
 * @brief Cards Get Rank
 * 		The function give the rank base on the card id.
 * @param[in]		_cardId - The card id	
 * @return 			Card rank
 * @retval  		{TWO,THREE,FOUR,FIVE,SIX,SEVEN,EIGHT,NINE,TEN,P,Q,K,A]
 */
CardsRank CardsGetRank(int _cardId);

/**
 * @brief Cards Get Id
 * 		The function give the id base on the card suit and rank.
 * @param[in]		_suit - The card suit
 * @param[in]		_rank - The card rank	
 * @return 			The card id
 */
int CardsGetId(int _suit, int _rank);

/**
 * @brief Printout the contents of the cards - for debugging and testing purposes
 * @param[in] 		_cards - Pointer to cards
 */
void CardsPrint(Cards* _cards);

/**
 * @brief Printout the contents of the cards hand - for debugging and testing purposes
 * @param[in] 		_suit - Card suit
 * @param[in] 		_cards - Pointer to cards vector
 */
void CardsHandPrint(CardsSuits _suit, Vector* _cards);

/**
 * @brief Printout the contents of the trick cards - for debugging and testing purposes
 * @param[in]  		_table - Integer array of the tricks table
 * @param[in]  		_nPlays - Number of plays on the trick 
 */
void CardsTrickPrint(int* _table, int _nPlays);

#endif /*__CARDS_H__*/




