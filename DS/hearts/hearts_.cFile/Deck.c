#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Deck.h"

#define MAGIC 0xdec00dec00dec000
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)

struct Deck{
			size_t m_magic;
			Cards* m_deck;/*vector of the cards*/
};

/*****************
DeckCreate
*****************/
/*
	The function create the deck
	The function create the cards
*/ 
Deck* DeckCreate(void)
{
	Deck* deck;
	Cards* cards;
	
	if(!(deck = (Deck*)malloc(sizeof(Deck)))) return NULL;
	if(!(cards = CardsCreate()))
	{ 
		free(deck);
		return NULL;
	}
	
	deck->m_deck = cards;
	deck->m_magic = MAGIC;
	
	return deck;
}
/*****************
DeckDestroy
*****************/
/*
	The function destroy the deck
	The function destroy the cards
*/
void DeckDestroy(Deck* _deck)
{
	if(!IS_INVALID(_deck))
	{
		CardsDestroy(_deck->m_deck);
		_deck->m_magic = -1;		
		free(_deck);
		_deck = NULL;
	}
}
/*****************
DeckShuffle
*****************/
/*
	The function shuffle the cards on thr deck
*/
ADTErr DeckShuffle(Deck* _deck)
{
	int i, randA, randB, cardA, cardB;
	Vector* vec;
	
	if(IS_INVALID(_deck)) return ERR_NOT_INITIALIZED;
	
	vec = CardsGiveVector(_deck->m_deck);
	srand (time(NULL));
	
	for(i = 0 ; i < NUM_OF_CARDS ; i++)
	{
		randA = rand() % NUM_OF_CARDS;
		randB = rand() % NUM_OF_CARDS;
		VectorGet(vec, (size_t)randA, &cardA);
		VectorGet(vec, (size_t)randB, &cardB);
		VectorSet(vec, (size_t)randA, cardB);
		VectorSet(vec, (size_t)randB, cardA);
	}
	return ERR_OK;
}

/*****************
DeckPrint
*****************/
void DeckPrint(Deck* _deck)
{
	CardsPrint(_deck->m_deck);
}

