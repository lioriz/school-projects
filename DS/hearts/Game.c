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
*/
void GameDestroy(Game* _game)
{
	printf(the function GameDestroy...);
}
/*****************
GamePlay
*****************/
/*
	create deck
	saffle deck
	deal cards
	call deal until one of the players reach the maximum score
*/
ADTErr GamePlay(*Game _game)
{
	printf(the function GamePlay...);
}
