#include <stdio.h>
#include <stdlib.h>

#include "Deal.h"

#define MAGIC 0xdea00dea00dea000
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)
#define NUM_OF_TRICKS 13

struct Deal{
			size_t m_magic;
			Player** m_players;/*pointer to the players of the game*/
			Trick* m_trick;/*the trick of the round*/
			int* m_dealScores;/*array of the players score inthe deal*/
};
/*****************
TrickCreate
*****************/
Trick* TrickCreate(int _nPlayers)
{
	Trick* trick;
	Vector* table;
	
	if(!(trick = (trick*)malloc(sizeof(Trick)))) return NULL;
	
	if(!(trick->m_table = VectorCreate(_nPlayers, 0)))
	{
		free(trick);
		return NULL;
	}
	
	trick->m_points = 0;
	trick->m_wasHeart = 0;
	
	return trick;
}
/*****************
TrickDestroy
*****************/
void TrickDestroy(Trick* _trick)
{
	VectorDestroy(_trick->m_table);
	free(_trick);
}

/****************************************************/
/*****************
DealCreate
*****************/
/*
	The function create the deal
	The function create the cards
	The function create the trick
*/
Deal* DealCreate(player* _players)
{
	Deal* deal;
		
	if(!(deal = (Deal*)malloc(sizeof(Deal)))) return NULL;
	
	if(!(deal->m_trick = TrickCreate(NUM_OF_PLAYERS)))
	{
		free(deal);
		return NULL;
	}
	
	if(!(deal->m_dealScors = (int*)malloc(NUM_OF_PLAYERS * sizeof(int))))
	{
		TrickDestroy(deal->trick);
		free(deal);
		return NULL;
	}
	
	deal->m_players = _players;
	deal->m_magic = MAGIC;
	return deal;
}
/*****************
DealDestroy
*****************/
/*
	The function destroy the deal
	The function destroy the trick
*/
void DealDestroy(Deal* _deal)
{
	if(!IS_INVALID(_deal))
	{
		TrickDestroy(deal->trick);
		_deal->m_magic = -1;
		free(_deal);
		_deal = NULL;
	}
}

/*****************
DealDeal
*****************/
/*
 	The function deal the cards to the players
*/
ADTErr DealDeal(Deal* _deal, Deck* _deck)
{
	int i, j, cardId;
	
	if(IS_INVALID(_deal) || IS_INVALID(_deak)) return ERR_NOT_INITIALIZED;
	
	for(i = 0 ; i < NUM_OF_TRICKS ; ++i)
	{
		for(j = 0 ; j < NUM_OF_PLAYERS ; ++j)
		{
			DeckGive(_dack, &cardId);
			PlayerTakeCard(_deck->m_players[j], cardId);
		}
	} 
	return ERR_OK
}

/*****************
DealPlay
*****************/
/*
	The function exchange the cards
	The function decide which plaeyer start
	The function start the trick
	The function decide who is the winner
	The function the winner start the next trick
	The function loop of 13 tricks
	The function update the game score
	
ADTErr DealPlay(ExchangeMode _mode, int* _score, int _round)TODO the scores are for the round
{
}
*/




