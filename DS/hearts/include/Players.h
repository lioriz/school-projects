#ifndef __PLAYERS_H__
#define __PLAYERS_H__

#define NUM_OF_PLAYERS 4

#include "Trick.h"
#include "Deck.h"

typedef struct Player Player;
typedef enum PlayerType PlayerType;

/**
 * @brief Pleyar Create
 * 		create the player and initialize the pararmeters.
 * @param[in]	player name as string
 * @param[in]	player type robot/player	
 * @return pointer to player
 */
Player* PlayerCreate(char* _name, Type _playerType);

/**
 * @brief Pleyar Sestroy
 * 		destroy the player.
 * @param[in]	pointer to player
 * @return void
 */
void PlayerDestroy(Player* _player);

/**
 * @brief Pleyar Take Card
 * 		.
 * @param[in]	player name as string
 * @param[in]	player type robot/player	
 * @return pointer to player
 */
ADTErr PlayerTakeCard(Player* _player, int _cardId);
ADTErr PlayerDisCard(Player* _player, int _cardId);
int PlayerHaveCard(Player* _player, int _cardId);
ADTErr PlayerDisCard(Player* _player, Trick* _trick);
ADTErr PlayerGetTrick(Player* _player, Trick* _trick);


#endif /*__PLAYERS_H__*/
