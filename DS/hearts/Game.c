#include <stdio.h>
#include <stdlib.h>

#include "Game.h"

struct Game{
		Player* m_players;
		int*     m_score;
		ExchangeMode m_mode;
};

typedef enum {
					left,
					right,
					front,
					none
} ExchangeMode;

/*****************
GameCreate
*****************/
/*
	create game.	
	create array of players.
*/
Game* GameCreate(void)
{
	printf(the function GmeCreate...);
}
/*****************
GameDestroy
*****************/
/*
	destroy game.
	destroy playes.	
*/
void GameDestroy(Game* _game)
{
	printf(the function GameDestroy...);
}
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
*/
ADTErr GamePlay(*Game _game)
{
	printf(the function GamePlay...);
}
