#include <stdio.h>
#include <stdlib.h>

#include "Players.h"
#include "Sorting.h"

#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)
#define MAGIC 0xfae00fae00fae000

struct Player{
				size_t m_magic;
				char* m_name;/*the name of the player*/
				PlayerType m_type;/*the type of the player- robot/player*/
				Vector** m_hand;/*the players cards*/
				Vector* m_tricks;/*the tricks that the player took*/
				int m_nOfTakes;/*the number of times the plyer took the trick*/
};

static int Acsending(int _first, int _second)
{
	return _second - _first;
}

/*********************************************************/
/*****************
Player Create
*****************/
/*
	The function create the player
	The function create the hand
	The function create the vector for the taken tricks
*/
Player* PlayerCreate(char* _name, PlayerType _playerType)
{
	Player* player;
	int i;
	
	if(!(player = (Player*)malloc(sizeof(Player)))) return NULL;
	
	if(!(player->m_tricks = VectorCreate(NUM_OF_PLAYERS, NUM_OF_PLAYERS)))
	{
		free(player);
		return NULL;
	}
	
	if(!(player->m_hand = (Vector**)malloc(NUM_OF_PLAYERS * sizeof(Vector*))))
	{
		VectorDestroy(player->m_tricks);
		free(player);
		return NULL;
	}
	
	for(i = 0 ; i < SUI_NUM ; ++i)
	{
		if(!(player->m_hand[i] = VectorCreate(NUM_OF_RANKS, 0)))
		{
			for(i -= 1 ; i >= 0 ; --i)
			{
				VectorDestroy(player->m_hand[i]);
			}
			free(player->m_hand);
			free(player);
			return NULL;
		}
	}
	
	player->m_name = _name;
	player->m_type = _playerType;
	player->m_nOfTakes = 0;
	player->m_magic = MAGIC;
	
	return player;
}

/*****************
PlayerDestroid
*****************/
/*
	The function destroy the player
	The function destroy the hand
	The function destroy the tricks
*/
void PlayerDestroid(Player* _player)
{
	int i;
	
	if(!IS_INVALID(_player))
	{
		VectorDestroy(_player->m_trick);
		for(i = 0 ; i < SUI_NUM ; ++i)
		{
			VectorDestroy(player->m_hand[i]);
		}
		free(_player->m_hand);
		_player->m_magic = -1;
		free(_player);
		_player = NULL;
	}
}
/*****************
PlayerTakeCard
*****************/
/*
	take card, check the suit, add to hand vector.
TODO sort after action*/
ADTErr PlayerTakeCard(Player* _player, int _cardId)
{
	CardsSuits suit;
	
	if(IS_INVALID(_player)) return ERR_NOT_INITIALIZED;
	
	suit = CardsGetSuit(_cardId);
	VectorAdd(_player->m_cards[suit], CardsGetRank(_cardId));
	InsertionSort(_player->m_cards[suit], Acsending);
	
	return ERR_OK;	
}
/*****************
PlayergiveCard
*****************/
/*
	give card base on the status in the hand.
ADTErr PlayerDisCard(Player* _player, int* _cardId)
{TODO sort after action
}
*/
/*****************
PlayerHaveCard
*****************/
/*
	check if the player have card base on the card id
int PlayerHaveCard(Player* _player, int _cardId)
{
}
*/

/*****************
PlayerPlay
*****************/
/*
	the player play with the trick
ADTErr PlayerPlay(Player* _player, Trick* _trick)
{
}
*/
/*****************
PlayerGetTrick
*****************/
/*
	the player add the card to the trick vector and add one to the numer of takes
ADTErr PlayerGetTrick(Player* _player, Trick* _trick)
{
}
*/




