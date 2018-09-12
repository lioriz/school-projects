#ifndef __GAME_H__
#define __GAME_H__

#include "Ruond.h"
#include "Players.h"
#include "ADTDefs.h"

typedef struct Game Game;

Game* GameCreate(void);
void GameDestroy(Game* _game);
ADTErr GamePlay(*Game _game);

#endif /*__GAME_H__*/
