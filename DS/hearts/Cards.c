#include <stdio.h>
#include <stdlib.h>

#include "Cards.h"

struct Cards{
				int* m_cards;
				int m_nOfCards;
};

enum CardsSuits{
					clubs,
					hearts,
					dimonds,
					spades
};

/*****************
CardsGetSuit
*****************/
ADTErr CardsGetSuit(int _cardId);
{
	printf(the function CardsGetSuit...);
}
/*****************
CardsGetRank
*****************/
ADTErr CardsGetRank(int _cardId);
{
	printf(the function CardsGetRank...);
}
/*****************
CardsGetId
*****************/
ADTErr CardsGetId(int _suit, int _rank);
{
	printf(the function CardsGetId...);
}
/*****************
CardsInit
*****************/
ADTErr CardsInit(Cards* _cards);
{
	printf(the function CardsInit...);
}
/*****************
CardsPrint
*****************/
void CardsPrint(int _cards, int _nOfCards);
{
	printf(the function CardsPrint...);
}

