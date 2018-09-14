#include <stdio.h>
#include <stdlib.h>

#include "Players.h"

struct Player{
				char* m_name;/*the name of the player*/
				PlayerType m_type;/*the type of the player- robot/player*/
				Hand* m_hand;/*the players cards*/
				Vector* m_tricks;/*the tricks that the player took*/
				int m_nOfTakes;/*the number of times the plyer took the trick*/
};

typedef struct {/*the players hand, vector for every suit*/
				Vector* m_club;
				Vector* m_spade;
				Vector* m_dimond;
				Vector* m_heart;
}Hand;

enum PlayerType{
					robot,
					player
};

/*****************
Player Create
*****************/
/*
	create the player
	create the hand
*/
Player* PlayerCreate(char* _name, PlayerType _playerType)
{
	printf(the function PlayerCreate...);
}

/*****************
PlayerDestroid
*****************/
/*
	destroy the player
	destroy the hand
*/
void PlayerDestroid(Player* _player);
{
	printf(the function PlayerDestroid...);
}
/*****************
PlayerTakeCard
*****************/
/*
	take card, check the suit, add to hand vector.
*/
ADTErr PlayerTakeCard(Player* _player, int _cardId);
{
	printf(the function PlayerTakeCard...);
}
/*****************
PlayergiveCard
*****************/
/*
	give card base on the status in the hand.
*/
ADTErr PlayerDisCard(Player* _player, int* _cardId);
{
	printf(the function PlayerDisCard...);
}
/*****************
PlayerHaveCard
*****************/
/*
	check if the player have card base on the card id
*/
int PlayerHaveCard(Player* _player, int _cardId);
{
	printf(the function PlayerHaveCard...);
}
/*****************
PlayerPlay
*****************/
/*
	the player play with the trick
*/
ADTErr PlayerPlay(Player* _player, Trick* _trick);
{
	printf(the function PlayerDisCard...);
}
/*****************
PlayerGetTrick
*****************/
/*
	the player add the card to the trick vector and add one to the numer of takes
*/
ADTErr PlayerGetTrick(Player* _player, Trick* _trick);
{
	printf(the function PlayerGetTrick...);
}
/*****************
PlayerSortHand
*****************/
/*
	the function sort the cards in the hand
 */
ADTErr PlayerSortHand(Player* _player)
{

}



