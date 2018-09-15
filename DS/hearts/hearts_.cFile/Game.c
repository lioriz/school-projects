#include <stdio.h>
#include <stdlib.h>

#include "Game.h"

#define MAGIC 0xcae00cae00cae000

struct Game{
		Player* m_players;/*arrays of players*/
		int*     m_score;/*total score of the players*/
		ExchangeMode m_mode;/*the exchange mode of the round*/
		size_t m_magic;
};

/*****************
GameCreate
*****************/
/*
	create game.	
	create array of players.
Game* GameCreate(void)
{
}
*/
/*****************
GameDestroy
*****************/
/*
	destroy game.
	destroy playes.	
void GameDestroy(Game* _game)
{
}
*/
/*****************
GamePlay
*****************/
/*
	call dealcreate to create the deal.
	call deakcreate to create the deck.
	call deckshuffle 
	call dealdeal to deal the cards
	call dealplay until one of the players reach the maximum score
	destroy deck.
	destroy deal.
ADTErr GamePlay(*Game _game)
{
}
*/
