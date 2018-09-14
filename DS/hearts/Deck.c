#include <stdio.h>
#include <stdlib.h>

#include "Deck.h"

struct Deck{
			Cards* m_cards;/*vector of the cards*/
};

/*****************
DeckCreate
*****************/
/*
	create the deck
	create the cards
*/
Deck* DeckCreate(void);
{
	printf(the function DeckCreate...);
}
/*****************
DeckDestroy
*****************/
/*
	destroy the deck
	destroy the cards
*/
void DeckDestroy(Deck* _deck);
{
	printf(the function DeckDestroy...);
}
/*****************
DeckShuffle
*****************/
/*
	shuffle the cards on thr deck
*/
ADTErr DeckShuffle(Cards* _cards);
{
	printf(the function DeckShuffle...);
}

