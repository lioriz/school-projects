#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Deck.h"

#define MAGIC 0xdec00dec00dec000
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)

struct Deck{
			size_t m_magic;
			Vector* m_cards;/*vector of the cards*/
};

/*****************
DeckCreate
*****************/
/*
	The function create the deck
*/ 
Deck* DeckCreate(Vector* _cards)
{
	Deck* deck;
	
	if(_cards == NULL) return NULL;
	
	if(!(deck = (Deck*)malloc(sizeof(Deck)))) return NULL;
	
	deck->m_cards = _cards;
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
	int i, cardA, cardB, randA, randB;
  	
	
	if(IS_INVALID(_deck)) return ERR_NOT_INITIALIZED;
	
	srand (clock());
	
	for(i = 0 ; i < 769 ; i++)
	{
		randA = rand() % 769;
		randB = rand() % 769;
		
		VectorGet(_deck->m_cards, randA % NUM_OF_CARDS, &cardA);
		VectorGet(_deck->m_cards, randB % NUM_OF_CARDS, &cardB);
		VectorSet(_deck->m_cards, randA % NUM_OF_CARDS, cardB);
		VectorSet(_deck->m_cards, randB % NUM_OF_CARDS, cardA);
	}
	return ERR_OK;
}

/*****************
DeckTakeCard
*****************/
/*The function add card to the deck*/
ADTErr DeckTakeCard(Deck* _deck, int _cardId)
{
	return (IS_INVALID(_deck)) ? 	ERR_NOT_INITIALIZED : 
									VectorAdd(_deck->m_cards, _cardId);
}

/*****************
DeckGiveCard
*****************/
/*The function remove card to the deck*/
ADTErr DeckGiveCard(Deck* _deck, int* _cardId)
{
	return (IS_INVALID(_deck) || _cardId == NULL) ? ERR_NOT_INITIALIZED : 
													VectorDelete(_deck->m_cards, _cardId);
}

/*****************
DeckPrint
*****************/
void DeckPrint(Deck* _deck)
{
	CardsVectorPrint(_deck->m_cards);
}

