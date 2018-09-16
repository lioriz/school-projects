#include <stdio.h>
#include <stdlib.h>

#include "Game.h"

#define MAGIC 0xcae00cae00cae000
#define MAX_SCORE 100
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)

struct Game{
		size_t m_magic;
		Player** m_players;/*arrays of players*/
		int*     m_scores;/*total score of the players*/
		ExchangeMode m_mode;/*the exchange mode of the round*/
};
/*****************
GameMaxScore
*****************/
int GameMaxScore(Game* _game)
{
	int i, max;
	
	max = _game->m_scores[0];
	
	for(i = 1 ; i < NUM_OF_PLAYERS ; ++i)
	{
		if(_game->m_scores[i] > max)
		{
			max = _game->m_scores[i];
		}
	}
	
	return max;
}
/*****************
GamePrintscores
*****************/
void GamePrintscores(Game* _game)
{
	int i;
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		printf("The score of Player %d %s is %d.\n", i + 1, names[i], _game->m_scores[i]);
	}
}

/****************************************************************/
/*****************
GameCreate
*****************/
/*
	The function create game.	
	The function create array of players.
*/
Game* GameCreate(void)
{
	Game* game;
	int i, *scores;
	
	if(!(game = (Game*)malloc(sizeof(Game)))) return NULL;
	
	if(!(game->m_players = (Player**)malloc(NUM_OF_PLAYERS * sizeof(Player*)))) 
	{
		free(game);
		return NULL;
	}
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)/*TODO change the PlayerType to ((i == 0) ? player : robot)*/
	{
		if(!(game->players[i] = PlayerCreate(names[i], robot))) 
		{
			for(i -= 1 ; i >= 0 ; --i)
			{
				PlayerDestroy(players[i]);
			}
			free(game->m_players);
			free(game);
			return NULL;
		}
	}
	
	if(!(game->m_scores = (int*)calloc(NUM_OF_PLAYERS, sizeof(int)))) 
	{
		for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
		{
			PlayerDestroy(game->players[i]);
		}
		free(game->m_players);
		free(game);
		return NULL;
	}
	
	game->m_players = players;
	game->m_magic = MAGIC;
	
	return game;
}
/*****************
GameDestroy
*****************/
/*
	The function destroy game.
	The function destroy playes.	
*/
void GameDestroy(Game* _game)
{
	int i;
	if(!IS_INVALID(_game))
	{
		free(_game->m_scores);
		
		for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
		{
			PlayerDestroy(_game->m_players[i]);
		}
		
		_game->m_magic = -1;
		free(_game);
		_game = NULL;
	}
}
/*****************
GamePlay
*****************/
/*
	The function call dealcreate to create the deal.
	The function create the cards.
	The function call deakcreate to create the deck.
	The function call deckshuffle. 
	The function call dealdeal to deal the cards.
	The function call dealplay until one of the players reach the maximum score.
	The function destroy deck.
	The function destroy deal.
	The function destroy cards.
*/
ADTErr GamePlay(Game* _game)
{
	Cards* cards;
	Deck* deck;
	Deal* deal;
	Vector* cardsVec;
	int round = 1;
	
	if(IS_INVALID(_game)) return ERR_NOT_INITIALIZED;
	
	if(!(deal = DealCreate(_game->m_players))) return ERR_ALLOCATION_FAILED;
	
	if(!(cards = CardsCreate()))
	{
		DealDestroy(deal);
		CardsDestroy(cards);
		return ERR_ALLOCATION_FAILED;
	}
	
	cardsVec = CardsGiveVector(cards);
	
	if(!(deck = DeckCreate(cardsVec)))
	{
		DealDestroy(deal);
		CardsDestroy(cards);
		return ERR_ALLOCATION_FAILED;
	}
	
	
	while(GameMaxScore(_game) < MAX_SCORE)
	{
	DeckShuffle(deck);
	DealDeal(deck);
	DealPlay(round % xm_num, _game->m_scores, round);
	++round;
	GamePrintscores(_game);
	}
	
	printf("Thank you, game is over!\n");
	
	CardsDestroy(cards);
	DealDestroy(deal);
	DeckDestroy(deck);
	
	return ERR_OK;
}




