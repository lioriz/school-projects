#include <stdio.h>
#include <stdlib.h>

#include "Deck.h"

#define MAGIC 0xdec00dec00dec000

struct Deck{
			Cards* m_cards;/*vector of the cards*/
			size_t m_magic;
};

/*****************
DeckCreate
*****************/
/*
	create the deck
	create the cards
Deck* DeckCreate(void)
{
}
*/
/*****************
DeckDestroy
*****************/
/*
	destroy the deck
	destroy the cards
void DeckDestroy(Deck* _deck)
{
}
*/
/*****************
DeckShuffle
*****************/
/*
	shuffle the cards on thr deck
ADTErr DeckShuffle(Cards* _cards)
{
}
*/

