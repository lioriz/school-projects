#include <stdio.h>
#include <stdlib.h>

#include "Players.h"
#include "Vectors.h"

struct Player{
				char* m_name;
				Type m_type;
				Vector* m_hand;
				Vector* m_tricks;
				int m_nOfTakes;
};

typedef enum {
					clubs,
					hearts,
					dimonds,
					spades
} CardsSuits;

typedef enum {
					robot,
					player
} Type;
/*****************
PlayerCreate
*****************/
Player* PlayerCreate(char* _name, int _type)
{
	printf(the function PlayerCreate...);
}
/*****************
PlayerDestroid
*****************/
void PlayerDestroid(Player* _player);
{
	printf(the function PlayerDestroid...);
}
/*****************
PlayerTakeCard
*****************/
ADTErr PlayerTakeCard(Player* _player, int _cardId);
{
	printf(the function PlayerTakeCard...);
}
/*****************
PlayerDisCard
*****************/
ADTErr PlayerDisCard(Player* _player, int _cardId);
{
	printf(the function PlayerDisCard...);
}
/*****************
PlayerHaveCard
*****************/
int PlayerHaveCard(Player* _player, int _cardId);
{
	printf(the function PlayerHaveCard...);
}
/*****************
PlayerDisCard
*****************/
ADTErr PlayerDisCard(Player* _player, Trick* _trick);
{
	printf(the function PlayerDisCard...);
}
/*****************
PlayerGetTrick
*****************/
ADTErr PlayerGetTrick(Player* _player, Trick* _trick);
{
	printf(the function PlayerGetTrick...);
}
