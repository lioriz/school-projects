#include <stdio.h>
#include <stdlib.h>

#include "Game.h"

#define MAGIC 0xcae00cae00cae000
#define MAX_SCORE 100
#define SOOTING_THE_MOON 26
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)

static char* s_names[] = {"player", "avigdor", "izrael", "rock"};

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
GamePrintScores
*****************/
void GamePrintScores(Game* _game)
{
	int i;
	
	printf("Deal scores\n");
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		printf("The score of Player %d %s is %d.\n", i + 1, s_names[i], _game->m_scores[i]);
	}
}
/*****************
UpdateScors
*****************//*TODO move to Ruls.c*/
void UpdateScors(Game* _game, int* _scores)
{
	int i, j;
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		if(_scores[i] == SOOTING_THE_MOON)
		{
			for(j = 0 ; j < i ; ++j)
			{
				_game->m_scores[j] += SOOTING_THE_MOON;
			}
			for(j = i + 1 ; j < NUM_OF_PLAYERS ; ++j)
			{
				_game->m_scores[j] += SOOTING_THE_MOON;
			} 
			
			return;
		}
		
		_game->m_scores[i] += _scores[i];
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
	int i;
	
	if(!(game = (Game*)malloc(sizeof(Game)))) return NULL;
	
	if(!(game->m_players = (Player**)malloc(NUM_OF_PLAYERS * sizeof(Player*)))) 
	{
		free(game);
		return NULL;
	}
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)/*TODO change the PlayerType in PlayerCreate to ((i == 0) ? player : robot)*/
	{
		if(!(game->m_players[i] = PlayerCreate(s_names[i], robot))) 
		{
			for(i -= 1 ; i >= 0 ; --i)
			{
				PlayerDestroy(game->m_players[i]);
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
			PlayerDestroy(game->m_players[i]);
		}
		free(game->m_players);
		free(game);
		return NULL;
	}
	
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
	The function create the deal.
	The function create the deck.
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
	int round = 1, *scores;
	
	scores = (int*)calloc(NUM_OF_PLAYERS, sizeof(int));
	if(IS_INVALID(_game)) return ERR_NOT_INITIALIZED;
	
	if(!(deal = DealCreate(_game->m_players))) return ERR_ALLOCATION_FAILED;
	
	if(!(cards = CardsCreate()))
	{
		DealDestroy(deal);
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
	
	DealDeal(deal, deck);
	DealPlay(deal, round % xm_num, &scores);
	
	PlayersEmptyHands(_game->m_players, deck);
	
	UpdateScors(_game, scores);
	++round;
	
	GamePrintScores(_game);
	}
	
	printf("Thank you, the game is over!\n");
	
	free(scores);
	CardsDestroy(cards);
	DealDestroy(deal);
	DeckDestroy(deck);
	
	return ERR_OK;
}




