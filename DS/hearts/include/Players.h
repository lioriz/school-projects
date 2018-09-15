#ifndef __PLAYERS_H__
#define __PLAYERS_H__

#define NUM_OF_PLAYERS 4

#include "Trick.h"
#include "Deck.h"

typedef struct Player Player;

typedef enum{
					robot,
					player
}PlayerType;

/**
 * @brief Pleyar Create
 * 		create the player and initialize the pararmeters.
 * @param[in]	player name as string
 * @param[in]	player type robot/player	
 * @return pointer to player
 */
Player* PlayerCreate(char* _name, PlayerType _playerType);

/**
 * @brief Player Destroy
 * 		destroy the player.
 * @param[in]	pointer to player
 * @return void
 */
void PlayerDestroy(Player* _player);

/**
 * @brief Player Take Card
 * 		the player get the card and put it in the vector
 * @param[in]	pointer to player
 * @param[in]	card id as integer	
 * @return ERR_OK on success
 */
ADTErr PlayerTakeCard(Player* _player, int _cardId);

/**
 * @brief Player Give Card
 * 		the player gives card
 * @param[in]	pointer to player
 * @param[in/out]	pointer to integer 	
 * @return ERR_OK on success
 */
ADTErr PlayerGiveCard(Player* _player, int* _cardId);

/**
 * @brief Player Have Card
 * 		check if the player have card
 * @param[in]	pointer to player
 * @param[in]	card id as integer	 	
 * @return 1 if found, 0 if not
 */
int PlayerHaveCard(Player* _player, int _cardId);

/**
 * @brief Player Play
 * 		the player play with the trick
 * @param[in]	pointer to player
 * @param[in/out]	pointer to trick	 	
 * @return ERR_OK on success
 */
ADTErr PlayerPlay(Player* _player, Trick* _trick);

/**
 * @brief Player Get Trick
 * 		the player receive the trick
 * @param[in]	pointer to player
 * @param[in/out]	pointer to trick	 	
 * @return ERR_OK on success
 */
ADTErr PlayerGetTrick(Player* _player, Trick* _trick);

/**
 * @brief Player Sort Hand
 * 		the function sort the cards in the hand
 * @param[in]	pointer to player
 * @return ERR_OK on success
 */
ADTErr PlayerSortHand(Player* _player);


#endif /*__PLAYERS_H__*/





