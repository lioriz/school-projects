#ifndef __PLAYERS_H__
#define __PLAYERS_H__

#include "ADTDefs.h"
#include "Trick.h"

typedef struct Player Player;

Player* PlayerCreate(char* _name, int _type);
void PlayerDestroid(Player* _player);
ADTErr PlayerTakeCard(Player* _player, int _cardId);
ADTErr PlayerDisCard(Player* _player, int _cardId);
int PlayerHaveCard(Player* _player, int _cardId);
ADTErr PlayerDisCard(Player* _player, Trick* _trick);
ADTErr PlayerGetTrick(Player* _player, Trick* _trick);


#endif /*__PLAYERS_H__*/
