#include <stdio.h>
#include <stdlib.h>

#include "Cards.h"
#include "TTY.h"

#define MAGIC 0xcad00cad00cad000
#define NUM_OF_RANKS 13
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)

struct Cards{
				size_t m_magic;
				Vector* m_cards; /*vector of the cards*/
};

/*arrays of string for the print functions*/
static char* suit[] = { CHR_CLUB, CHR_HEART, CHR_SPADE, CHR_DIAMOND};
static char* rank[] = {"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
static char* color[] = {TXT_NORMAL, TXT_RED};

/*****************
SingleCardPrint
*****************/
void SingleCardPrint(CardsSuits _suit, CardsRank _rank)
{
	printf("%s%s%s  ", color[_suit % 2], rank[_rank], suit[_suit]);
}


/*****************************************************************************/
/*****************
CardsCreate
*****************/
/*
	The function create the cards and initialize the cards id. 
*/
Cards* CardsCreate(void)
{
	Cards* cards;
	Vector* vector;
	int i;
	
	/*allocate the cards and the cards vector, 
	if allocation fail return NULL*/
	if(!(cards = (Cards*)malloc(sizeof(Cards)))) return NULL;
	if(!(vector = VectorCreate(NUM_OF_CARDS, 0)))
	{
		free(cards);
		return NULL;
	}
	
	cards->m_cards = vector;
	cards->m_magic = MAGIC;
	
	/*initialize the cards*/
	for(i = 0 ; i < NUM_OF_CARDS ; ++i)
	{
		VectorAdd(cards->m_cards, i);
	}
	
	return cards;
}

/*****************
CardsDestroy
*****************/
/*
	The function destroy the cards.
	The function call VectorDestroy to destroy the cards vector.
*/
void CardsDestroy(Cards* _cards)
{
	if(!IS_INVALID(_cards))
	{
		VectorDestroy(_cards->m_cards);
		_cards->m_magic = -1;
		free(_cards);
		_cards = NULL;
	}
}

/*****************
CardsGiveVector
*****************/
/*
	The function gives the cards vector.
*/
Vector* CardsGiveVector(Cards* _cards)
{
	if(IS_INVALID(_cards)) return NULL;
	
	return _cards->m_cards;
}
/*****************
CardsGetSuit
*****************/
/*
	The function check the id number of the card and return the suit number
*/
CardsSuits CardsGetSuit(int _cardId)
{
 	return _cardId / NUM_OF_RANKS;
}
/*****************
CardsGetRank
*****************/
/*
	The function check the id number of the card and return the rank number
*/
CardsRank CardsGetRank(int _cardId)
{
	return _cardId % NUM_OF_RANKS;
}
/*****************
CardsGetId
*****************/
/*
	The function check the suit and the rank number of the card and return the id number
*/
int CardsGetId(int _suit, int _rank)
{
	return _suit * NUM_OF_RANKS + _rank;
}
/*****************
CardsPrint
*****************/
/*
	Printout the contents of the cards for debugging and testing purposes
*/
void CardsPrint(Cards* _cards)
{
	int i, cardId;
	for(i = 0 ; i < NUM_OF_CARDS ; ++i)
	{
		VectorGet(_cards->m_cards, (size_t)i, &cardId);
		SingleCardPrint(cardId / NUM_OF_RANKS, cardId % NUM_OF_RANKS);
	}
	printf("\n");
}

/*****************
CardsHandPrint
*****************/
/*
	Printout the contents of the cards hand for debugging and testing purposes
*/
void CardsHandPrint(CardsSuits _suit, Vector* _cards)
{
	int i, cardId, nItems;
	VectorItemsNum(_cards, (size_t*)&nItems);
	for(i = 0 ; i < nItems ; ++i)
	{
		VectorGet(_cards, (size_t)i, &cardId);
		SingleCardPrint(_suit, cardId);
	}
	printf("\n");
}
/*****************
CardsVectorPrint
*****************/
/*
	Printout the contents of the vector cards for debugging and testing purposes
*/
void CardsVectorPrint(Vector* _cards)
{
	int i, cardId, nItems;
	VectorItemsNum(_cards, (size_t*)&nItems);
	for(i = 0 ; i < nItems ; ++i)
	{
		VectorGet(_cards, (size_t)i, &cardId);
		SingleCardPrint(cardId / NUM_OF_RANKS, cardId % NUM_OF_RANKS);
	}
	printf("\n");
}



