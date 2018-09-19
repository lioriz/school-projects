#include <stdio.h>
#include <stdlib.h>

#include "Deal.h"

#define MAGIC 0xdea00dea00dea000
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)
#define NUM_OF_TRICKS 13
#define FIRST_CARD_ID 0
#define NUM_OF_EXCHANGE 3

static char* s_names[] = {"player", "avigdor", "izrael", "rock"};

struct Deal{
			size_t m_magic;
			Player** m_players;/*pointer to the players of the game*/
			Trick* m_trick;/*the trick of the round*/
			int* m_dealScores;/*array of the players score in the deal*/
};

typedef void (*ExMd)(Deal* _deal, ExchangeMode _mode);

/*****************
Left
*****************/
static void Left(Deal* _deal, ExchangeMode _mode)
{
	int i, j, moveTo[2][NUM_OF_EXCHANGE];
	
	for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
	{
		PlayerGiveCard(_deal->m_players[0], &moveTo[0][j]);
	}
	
	for(i = 1 ; i < NUM_OF_PLAYERS ; ++i)
	{
		for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
		{
			PlayerGiveCard(_deal->m_players[i], &moveTo[i % 2][j]);
		}
		for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
		{
			PlayerTakeCard(_deal->m_players[i], moveTo[(i - 1) % 2][j]);
		}		
	}
	
	for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
	{
		PlayerTakeCard(_deal->m_players[0], moveTo[(i - 1) % 2][j]);
	}
}
/*****************
Right
*****************/
static void Right(Deal* _deal, ExchangeMode _mode)
{
	int i, j, moveTo[2][NUM_OF_EXCHANGE];
	
	for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
	{
		PlayerGiveCard(_deal->m_players[0], &moveTo[NUM_OF_PLAYERS % 2][j]);
	}
	
	for(i = NUM_OF_PLAYERS - 1 ; i > 0 ; --i)
	{
		for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
		{
			PlayerGiveCard(_deal->m_players[i], &moveTo[i % 2][j]);
		}
		for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
		{
			PlayerTakeCard(_deal->m_players[i], moveTo[(i - 1) % 2][j]);
		}		
	}
	
	for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
	{
		PlayerTakeCard(_deal->m_players[0], moveTo[(i - 1) % 2][j]);
	}
}

/*****************
Front
*****************/
static void Front(Deal* _deal, ExchangeMode _mode)
{
	int i, j, moveTo[2][NUM_OF_EXCHANGE];
	
	for(i = 0 ; i < NUM_OF_PLAYERS / 2 ; ++i)
	{
		for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
		{
			PlayerGiveCard(_deal->m_players[i], 										&moveTo[0][j]);
			PlayerGiveCard(_deal->m_players[(i + NUM_OF_PLAYERS / 2) % NUM_OF_PLAYERS], &moveTo[1][j]);
		}
		for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
		{
			PlayerTakeCard(_deal->m_players[i], 										moveTo[1][j]);
			PlayerTakeCard(_deal->m_players[(i + NUM_OF_PLAYERS / 2) % NUM_OF_PLAYERS], moveTo[0][j]);
		}		
	}
}
/*****************
None
*****************/
static void None(Deal* _deal, ExchangeMode _mode)
{
	return;
}

/*****************
TrickCreate
*****************/
static Trick* TrickCreate(int _nPlayers)
{
	Trick* trick;
	
	if(!(trick = (Trick*)malloc(sizeof(Trick)))) return NULL;
	
	if(!(trick->m_table = VectorCreate(_nPlayers, 0)))
	{
		free(trick);
		return NULL;
	}
	
	trick->m_wasHearts = 0;
	
	return trick;
}
/*****************
TrickDestroy
*****************/
static void TrickDestroy(Trick* _trick)
{
	VectorDestroy(_trick->m_table);
	free(_trick);
}
/*****************
DealExchangemode
*****************/
static void DealExchangemode(Deal* _deal, ExchangeMode _mode)
{
	ExMd ExMdFunc[4] = {Left, Right, Front, None};
	
	ExMdFunc[_mode](_deal, _mode);
}

/*****************
DealEndTrick
*****************/
static void DealEndTrick(Deal* _deal, int* _beginnerIndex)
{
	CardsSuits suit;
	int i, cardId, maxRank, points = 0;
	
	VectorGet(_deal->m_trick->m_table, 0, &cardId);
	
	suit = CardsGetSuit(cardId);
	maxRank = CardsGetRank(cardId);
	*_beginnerIndex = 0;
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		VectorGet(_deal->m_trick->m_table, 0, &cardId);
		
		points += (CardsGetSuit(cardId) == SUI_HEARTS) ? 1 : 
				  (CardsGetSuit(cardId) == SUI_SPADES && CardsGetRank(cardId) == RNK_Q) ? 13 : 0;
		
		if(CardsGetSuit(cardId) == SUI_HEARTS) _deal->m_trick->m_wasHearts = 1;
				  
		if(CardsGetSuit(cardId) == suit && CardsGetRank(cardId) > maxRank)
		{
			maxRank = CardsGetRank(cardId);
			*_beginnerIndex = i;
		}
	}
	_deal->m_dealScores[*_beginnerIndex] += points;
	
	printf("Trick winner is %s", s_names[*_beginnerIndex]);
	CardsVectorPrint(_deal->m_trick->m_table);
	
	PlayerGetTrick(_deal->m_players[*_beginnerIndex], _deal->m_trick);
}

/****************************************************/
/*****************
DealCreate
*****************/
/*
	The function create the deal
	The function create the trick
*/
Deal* DealCreate(Player** _players)
{
	Deal* deal;
		
	if(!(deal = (Deal*)malloc(sizeof(Deal)))) return NULL;
	
	if(!(deal->m_trick = TrickCreate(NUM_OF_PLAYERS)))
	{
		free(deal);
		return NULL;
	}
	
	if(!(deal->m_dealScores = (int*)malloc(NUM_OF_PLAYERS * sizeof(int))))
	{
		TrickDestroy(deal->m_trick);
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
		TrickDestroy(_deal->m_trick);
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
 	The function call DeckGiveCard
 	The function call PlayerTakeCard
*/
ADTErr DealDeal(Deal* _deal, Deck* _deck)
{
	int i, j, cardId;
	
	if(IS_INVALID(_deal) || _deck == NULL) return ERR_NOT_INITIALIZED;
	
	for(i = 0 ; i < NUM_OF_TRICKS ; ++i)
	{
		for(j = 0 ; j < NUM_OF_PLAYERS ; ++j)
		{
			DeckGiveCard(_deck, &cardId);
			PlayerTakeCard(_deal->m_players[j], cardId);
		}
	} 
	return ERR_OK;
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
*/
ADTErr DealPlay(Deal* _deal, ExchangeMode _mode, int* _score[NUM_OF_PLAYERS])
{
	int i, beginnerIndex, nOfTricks;
	
	if(IS_INVALID(_deal) || _score == NULL) return ERR_NOT_INITIALIZED;
	
	DealExchangemode(_deal, _mode);
	
	for(beginnerIndex = 0 ; beginnerIndex < NUM_OF_PLAYERS ; ++beginnerIndex)
	{
		if(PlayerHaveCard(_deal->m_players[beginnerIndex], FIRST_CARD_ID))
		{
			for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
			{
				PlayerPlayFirst(_deal->m_players[(beginnerIndex + i) % NUM_OF_PLAYERS], _deal->m_trick);
			}
			break;
		}
	}
	
	DealEndTrick(_deal, &beginnerIndex);
	
	nOfTricks = 1;
	
	while(nOfTricks < NUM_OF_TRICKS)
	{
		for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
		{
			PlayerPlay(_deal->m_players[(beginnerIndex + i) % NUM_OF_PLAYERS], _deal->m_trick);
		}
		
		DealEndTrick(_deal, &beginnerIndex);
		
		++nOfTricks;
	}
	
	*_score = _deal->m_dealScores;
	
	return ERR_OK;
}




