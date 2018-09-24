#ifndef __PLAYERS_H__
#define __PLAYERS_H__

#include "Deck.h"
#include "Trick.h"

#define NUM_OF_PLAYERS 4



typedef struct Player Player;

typedef enum{
					robot,
					player
}PlayerType;

/**
 * @brief Pleyar Create
 * 		The function create the player and initialize the pararmeters.
 * @param[in]		_name - Player name as string
 * @param[in]		_playerType - Player type robot/player	
 * @return 			Pointer to player
 * @retval  		NULL on fail
 */
Player* PlayerCreate(char* _name, PlayerType _playerType);

/**
 * @brief Player Destroy
 * 		The function destroy the player.
 * @param[in]		_player - Pointer to player
 * @return 			Void
 */
void PlayerDestroy(Player* _player);

/**
 * @brief Player Take Card
 * 		The function add card to the hand
 * @param[in]		_player - Pointer to player
 * @param[in]		_cardId - card id as integer	
 * @return 			ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, _player not initialized
 */
ADTErr PlayerTakeCard(Player* _player, int _cardId);

/**
 * @brief Player Give Card
 * 		The function delete card from the hand 
 * @param[in]		_player - pointer to player
 * @param[in/out]	cardId - pointer to integer 	
 * @return 			ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, _player/_cardId not initialized
 */
ADTErr PlayerGiveCard(Player* _player, int* _cardId);

/**
 * @brief Player Have Card
 * 		The function check if the player have card
 * @param[in]		_player - pointer to player
 * @param[in]		_cardId - card id as integer	 	
 * @return 			1 if found, 0 if not
 */
int PlayerHaveCard(Player* _player, int _cardId);

/**
 * @brief Player Play First
 * 		The function play play the first trick of the round
 * @param[in]		_player - pointer to player
 * @param[in/out]	_trick - pointer to trick	 	
 * @return 			ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, _player/_trick not initialized
 */
ADTErr PlayerPlayFirst(Player* _player, Trick* _trick);
/**
 * @brief Player Play
 * 		The function play the trick
 * @param[in]		_player - pointer to player
 * @param[in/out]	_trick - pointer to trick	 	
 * @return ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, _player/_trick not initialized
 */
ADTErr PlayerPlay(Player* _player, Trick* _trick);


/**
 * @brief Player Get Trick
 * 		The function receive the trick
 * @param[in]		_player - pointer to player
 * @param[in/out]	_trick - pointer to trick	 	
 * @return 			ERR_OK on success
 * @retval 			ERR_NOT_INITIALIZED  error, _player/_trick not initialized
 */
ADTErr PlayerGetTrick(Player* _player, Trick* _trick);

ADTErr PlayersEmptyHands(Player** _players, Deck* _deck);

void PlayersHandPrint(Player** _players);


#endif /*__PLAYERS_H__*/





