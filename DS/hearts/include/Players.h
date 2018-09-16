#ifndef __PLAYERS_H__
#define __PLAYERS_H__

#include "Deck.h"
#include "Trick.h"

#define NUM_OF_PLAYERS 4

char* names[] = {"avigdor", "izrael", "rock", "climbing"};

typedef struct Player Player;

typedef enum{
					robot,
					player
}PlayerType;

/**
 * @brief Pleyar Create
 * 		The function create the player and initialize the pararmeters.
 * @param[in]		Player name as string
 * @param[in]		Player type robot/player	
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
 * 		the player get the card id and put it in the hand
 * @param[in]	pointer to player
 * @param[in]	card id as integer	
 * @return ERR_OK on success
 */
ADTErr PlayerTakeCard(Player* _player, int _cardId);

/**
 * @brief Player Give Card
 * 		the player give card from his hand 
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





