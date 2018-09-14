#include <stdio.h>
#include <stdlib.h>

#include "Game.h"

struct Game{
		Player* m_players;/*arrays of players*/
		int*     m_score;/*total score of the players*/
		ExchangeMode m_mode;/*the exchange mode of the round*/
};

typedef enum {/*excange mode for the three cards at the beginning of each deal*/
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
