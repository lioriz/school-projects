#include <stdio.h>
#include <stdlib.h>

#include "Cards.h"

struct Cards{
				vector* m_cards; /*vector of the cards*/
};

enum CardsSuits{
					CLUBS = 0,
					HEARTS,
					DIMONDS,
					SPADES
};

enum CardsRank{
					TWO = 0,
					THREE,
					FOUR,
					FIVE,
					SIX,
					SEVEN,
					EIGHT,
					NINE,
					P,
					Q,
					K,
					A
};

/*****************
CardsCreate
*****************/
/*
	create the cards and initialize the cards id 
*/
Cards* CardsCreate(int _nOfCards);

/*****************
CardsDestroy
*****************/
/*
	destroy cards
*/
Cards* CardsDestroy(Cards* _cards);
/*****************
CardsGetSuit
*****************/
/*
	check the id number of the card and return the suit number
*/
CardsSuits CardsGetSuit(int _cardId);
{
	printf(the function CardsGetSuit...);
}
/*****************
CardsGetRank
*****************/
/*
	check the id number of the card and return the rank number
*/
CardsRank CardsGetRank(int _cardId);
{
	printf(the function CardsGetRank...);
}
/*****************
CardsGetId
*****************/
/*
	check the suit and the rank number of the card and return the id number
*/
int CardsGetId(int _suit, int _rank);
{
	printf(the function CardsGetId...);
}
/*****************
CardsPrint
*****************/
/*
	Printout the contents of the cards for debugging and testing purposes
*/
void CardsPrint(Cards* _cards);

/*****************
CardsHandPrint
*****************/
/*
	Printout the contents of the cards hand for debugging and testing purposes
*/
void CardsHandPrint(CardsSuits _suit, Vector* _cards);
/*****************
CardsTrickPrint
*****************/
/*
	Printout the contents of the trick cards for debugging and testing purposes
*/
void CardsTrickPrint(int* _table);



