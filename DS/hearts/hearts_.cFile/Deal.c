#include <stdio.h>
#include <stdlib.h>

#include "Deal.h"

#define MAGIC 0xdea00dea00dea000
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)
#define NUM_OF_TRICKS 13
#define FIRST_CARD_ID 0
#define NUM_OF_EXCHANGE 3

static char* s_names[] = {"You", "ROBOT_1", "ROBOT_2", "ROBOT_3"};

struct Deal{
			size_t m_magic;
			Player** m_players;/*pointer to the players of the game*/
			Trick* m_trick;/*the trick of the round*/
			int* m_dealScores;/*array of the players score in the deal*/
};

/*Pointer to exchange mode functions*/
typedef void (*ExMd)(Deal* _deal);

/*****************
Left
*****************/
/*
The function exchange the cards to the left, the function save the card of the first player and in each iteration save the card of the next player and give him the cards of the previos player.
In the end the function give the cards of the last player to the first player. 
*/
static void Left(Deal* _deal)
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
/*
The function exchange the cards to the left, the function save the card of the first player and in each iteration save the card of the next player and give him the cards of the previos player.
In the end the function give the cards of the last player to the first player. 
*/
static void Right(Deal* _deal)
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
			PlayerTakeCard(_deal->m_players[i], moveTo[(i + 1) % 2][j]);
		}		
	}
	
	for(j = 0 ; j < NUM_OF_EXCHANGE ; ++j)
	{
		PlayerTakeCard(_deal->m_players[0], moveTo[(i + 1) % 2][j]);
	}
}

/*****************
Front
*****************/
/*
The function exchange the cards between one player the the player in front of him. 
*/
static void Front(Deal* _deal)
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
/*
No exchange in the round.
*/
static void None(Deal* _deal)
{
	return;
}

/*****************
TrickCreate
*****************/
/*
The function create and initialize the trick.
*/
static Trick* TrickCreate(int _nPlayers)
{
	Trick* trick;
	
	if(!(trick = (Trick*)malloc(sizeof(Trick)))) return NULL;
	
	if(!(trick->m_table = VectorCreate(_nPlayers, 0)))
	{
		free(trick);
		return NULL;
	}
	
	trick->m_wasHeart = 0;
	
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
/*
The function calls the exchange mode function. 
*/
static void DealExchangemode(Deal* _deal, ExchangeMode _mode)
{
	ExMd ExMdFunc[4] = {Left, Right, Front, None};
	
	ExMdFunc[_mode](_deal);
}

/*****************
DealEndTrick
*****************/
/*
The function receive the deal and the beginner index as input, count the points of the trick and decide which player will get the points and start the next trick and update the beginner index. 
*/
static void DealEndTrick(Deal* _deal, int* _beginnerIndex)
{
	int i, cardFirstSuit, cardSuit, cardRank, cardId, maxRank, points = 0, loser = 0;
	
	VectorGet(_deal->m_trick->m_table, 0, &cardId);
	
	cardFirstSuit = CardsGetSuit(cardId);
	maxRank = CardsGetRank(cardId);
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		VectorGet(_deal->m_trick->m_table, i, &cardId);
		cardSuit = CardsGetSuit(cardId);
		cardRank = CardsGetRank(cardId);
		
		points += (cardSuit == SUI_HEARTS) ? 1 : 
				  (cardSuit == SUI_SPADES && cardRank == RNK_Q) ? 13 : 0;
		
		if(cardSuit == SUI_HEARTS) _deal->m_trick->m_wasHeart = 1;
				  
		if(cardSuit == cardFirstSuit && cardRank > maxRank)
		{
			maxRank = cardRank;
			loser = i;
		}
	}
	
	printf("\nThe beginner was %s\n", s_names[*_beginnerIndex]);
	
	*_beginnerIndex = (*_beginnerIndex + loser) % NUM_OF_PLAYERS;
	
	_deal->m_dealScores[*_beginnerIndex] += points;
	
	printf("\nThe player who takes the trick is %s.\n", s_names[*_beginnerIndex]);

	printf("The cards was:\n");
	CardsVectorPrint(_deal->m_trick->m_table);
	printf("**************************************************************************************************************************\n\n");
	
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
	The winner start the next trick
	The function loop of 13 tricks
	The function count the scores of the deals
*/
ADTErr DealPlay(Deal* _deal, ExchangeMode _mode, int** _score)
{
	int i, beginnerIndex, nOfTricks = 0;
	
	if(IS_INVALID(_deal) || _score == NULL) return ERR_NOT_INITIALIZED;
	
	/*PlayersHandPrint(_deal->m_players);*/
	
	DealExchangemode(_deal, _mode);
	
	/*PlayersHandPrint(_deal->m_players);*/
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)/*initialize the deal scores*/
	{
		_deal->m_dealScores[i] = 0;
	}
	
	_deal->m_trick->m_wasHeart = 0;/*initialize the trick*/
	
	for(beginnerIndex = 0 ; beginnerIndex < NUM_OF_PLAYERS ; ++beginnerIndex)/*play the first trick with two of club*/
	{
		if(PlayerHaveCard(_deal->m_players[beginnerIndex], FIRST_CARD_ID))
		{
			for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
			{
				PlayerPlayFirst(_deal->m_players[(beginnerIndex + i) % NUM_OF_PLAYERS], _deal->m_trick);
			}
			/*PlayersHandPrint(_deal->m_players);*/
			break;
		}
	}
	
	DealEndTrick(_deal, &beginnerIndex);
	
	++nOfTricks;
	
	while(nOfTricks < NUM_OF_TRICKS)/*play the next 12 tricks*/
	{
		for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
		{
			PlayerPlay(_deal->m_players[(beginnerIndex + i) % NUM_OF_PLAYERS], _deal->m_trick);
		}
		/*PlayersHandPrint(_deal->m_players);*/
		
		DealEndTrick(_deal, &beginnerIndex);
		
		++nOfTricks;
	}
	
	*_score = _deal->m_dealScores;
	
	return ERR_OK;
}




