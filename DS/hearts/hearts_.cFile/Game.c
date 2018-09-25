#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "Game.h"

#define MAGIC 0xcae00cae00cae000
#define MAX_SCORE 100
#define SOOTING_THE_MOON 26
#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)

static char* s_names[] = {"You", "ROBOT_1", "ROBOT_2", "ROBOT_3"};

struct Game{
		size_t m_magic;
		Player** m_players;/*arrays of players*/
		int*     m_scores;/*total score of the players*/
};
/*****************
GameMaxScore
*****************/
/*
The function receive the the game as input and return the maximum score of the players as integer.   
*/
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
/*
The function print the scores of the players.
*/
void GamePrintScores(Game* _game)
{
	int i;
	
	printf("Deal scores\n");
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		printf("The score of %s is %d.\n", s_names[i], _game->m_scores[i]);
	}
}
/*****************
UpdateScors
*****************/
/*
The function receive the scores of the deal an the game as input and update the scores of the game.
*/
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
			
			break;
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
	The function create array of scores.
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
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		/*If you want game with 4 robots and no player change the second argument in PlayerCreate to robot and highlight all the print function in GamePlay and DealPlay.*/
		
		if(!(game->m_players[i] = PlayerCreate(s_names[i], ((i == 0) ? player : robot)))) 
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
	The function create the deal.
	The function create the cards.
	The function create the deck.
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
	int round = 0, *scores;
	char endRound;
	
	if(IS_INVALID(_game)) return ERR_NOT_INITIALIZED;
	
	if(!(deal = DealCreate(_game->m_players))) return ERR_ALLOCATION_FAILED;
				
	if(!(scores = (int*)calloc(NUM_OF_PLAYERS, sizeof(int))))
	{
		DealDestroy(deal);
	}
	
	if(!(cards = CardsCreate()))
	{
		free(scores);
		DealDestroy(deal);
		return ERR_ALLOCATION_FAILED;
	}
	
	/*CardsPrint(cards);*/
	cardsVec = CardsGiveVector(cards);
	
	if(!(deck = DeckCreate(cardsVec)))
	{
		free(scores);
		DealDestroy(deal);
		CardsDestroy(cards);
		return ERR_ALLOCATION_FAILED;
	}
	
	
	while(GameMaxScore(_game) < MAX_SCORE)
	{
		DeckShuffle(deck);
		/*DeckPrint(deck);*/
		
		DealDeal(deal, deck);
		
		/*PlayersHandPrint(_game->m_players);*/
		
		DealPlay(deal, round % xm_num, &scores);
		
		PlayersEmptyHands(_game->m_players, deck);
		
		UpdateScors(_game, scores);
		++round;
		
		GamePrintScores(_game);
		
		printf("\nRound number %d is over.\n", round);
		
		while((endRound = getchar()) != '\n');
		
		printf("if you want to continue press y, else, press n\n");

		scanf("%c", &endRound);
		
		if(endRound == 'n')
		{
			break;
		}
	}
	
	printf("\nThank you, the game is over!\n");
	
	free(scores);
	CardsDestroy(cards);
	DealDestroy(deal);
	DeckDestroy(deck);
	
	return ERR_OK;
}




