#include <stdio.h>
#include <stdlib.h>

#include "Game.h"

struct Game{
		Player* m_players[4];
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
Game* GameCreate(void)
{
	printf(the function GmeCreate...);
}
/*****************
GameDestroy
*****************/
void GameDestroy(Game* _game)
{
	printf(the function GameDestroy...);
}
/*****************
GamePlay
*****************/
ADTErr GamePlay(*Game _game)
{
	printf(the function GamePlay...);
}
