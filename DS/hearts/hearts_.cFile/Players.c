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
/*****************
IsExist
*****************/
static int IsExist(Player* _player, CardsSuits _suit, CardsRank _rank)
{
	int i, nOfCards, cardRank;
	
	VectorItemsNum(_player->m_hand[_suit], (size_t*)&nOfCards);
	
	for(i = 0 ; i < nOfCards ; ++i)
	{
		VectorGet(_player->m_hand[_suit], (size_t)i, &cardRank);
		
		if(cardRank == _rank) return 1;
	}
	
	return 0;
}
/*****************
HandDeleteCard
*****************/
ADTErr HandDeleteCard(Vector* _hand, CardsRank _rank)
{
	int i, cardRank, nOfCards;
	
	VectorItemsNum(_hand, (size_t*)&nOfCards);
	
	for(i = 0 ; i < nOfCards ; ++i)
	{
		VectorGet(_hand, (size_t)i, &cardRank);
		if(cardRank == _rank)
		{
			for(i += 1 ; i < nOfCards ; ++i)
			{
				VectorGet(_hand, (size_t)i, 	&cardRank);
				VectorSet(_hand, (size_t)i - 1, cardRank);
			}
			VectorDelete(_hand, &cardRank);
			return ERR_OK;
		}
	}
	return ERR_NOT_FOUND;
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
			VectorDestroy(player->m_tricks);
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
void PlayerDestroy(Player* _player)
{
	int i;
	
	if(!IS_INVALID(_player))
	{
		VectorDestroy(_player->m_tricks);
		for(i = 0 ; i < SUI_NUM ; ++i)
		{
			VectorDestroy(_player->m_hand[i]);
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
	The function, add to hand vector according to the suit, sort the vector.
*/
ADTErr PlayerTakeCard(Player* _player, int _cardId)
{
	CardsSuits suit;
	
	if(IS_INVALID(_player)) return ERR_NOT_INITIALIZED;
	
	suit = CardsGetSuit(_cardId);
	VectorAdd(_player->m_hand[suit], CardsGetRank(_cardId));
	InsertionSort(_player->m_hand[suit], Acsending);
	
	return ERR_OK;	
}
/*****************
PlayergiveCard
*****************/
/*
	The function delete card from the hand and return it to the pointer.
*/
ADTErr PlayerGiveCard(Player* _player, int* _cardId)
{
	int i, minNumOfCards = 13, suitToGive;
	size_t numOfCards; 	
	
	if(IS_INVALID(_player) || _cardId == NULL) return ERR_NOT_INITIALIZED;
	
	if(_player->m_type == robot)
	{
		for(i = 1 ; i < SUI_NUM ; ++i)
		{
			VectorItemsNum(_player->m_hand[i], &numOfCards);
			
			if(numOfCards > 0 && numOfCards < minNumOfCards)
			{
				suitToGive = i;
			}
		}
		VectorDelete(_player->m_hand[suitToGive], _cardId);
	}
	
	else
	{
		/*if type == player*/
	}
	
	return ERR_OK;
}
/*****************
PlayerHaveCard
*****************/
/*
	The function check if the player have card base on the card id
*/
int PlayerHaveCard(Player* _player, int _cardId)
{
	return IsExist(_player, CardsGetSuit(_cardId), CardsGetRank(_cardId));
}

/*****************
PlayerPlayFirst
*****************/
/*
	The function play play the first trick of the round
	The first player play two of club
	The next players can play with every leagel card except heart and Quin of spade
*/
ADTErr PlayerPlayFirst(Player* _player, Trick* _trick)
{
	int suit = SUI_CLUBS, nOfCards, cardRank;
	
	if(IS_INVALID(_player) || _trick == NULL) return ERR_NOT_INITIALIZED;
	
	if(_player->m_type == robot)
	{
		VectorItemsNum(_trick->m_table, (size_t*)&nOfCards);
		
		if(nOfCards == 0)
		{
			HandDeleteCard(_player->m_hand[SUI_CLUBS], RNK_TWO);
			VectorAdd(_trick->m_table, CardsGetId(SUI_CLUBS, RNK_TWO));
		}
		
		else
		{
			while(suit < SUI_NUM)
			{
				VectorItemsNum(_player->m_hand[suit], (size_t*)&nOfCards);
				
				if(nOfCards != 0)
				{
					VectorDelete(_player->m_hand[suit], &cardRank);
					VectorAdd(_trick->m_table, CardsGetId(suit, cardRank));
					break;
				}
				++suit;
			}
		}
	}
	
	else
	{
	
	}
	
	return ERR_OK;
}

/*****************
PlayerPlay
*****************/
/*
	the player play with the trick
*/
ADTErr PlayerPlay(Player* _player, Trick* _trick)
{
	int suit = SUI_CLUBS, nOfCards, cardRank, cardId, count = 0;
	
	if(IS_INVALID(_player) || _trick == NULL) return ERR_NOT_INITIALIZED;
	
	if(_player->m_type == robot)
	{
		VectorItemsNum(_trick->m_table, (size_t*)&nOfCards);
		
		if(nOfCards == 0)
		{
			while(suit < SUI_NUM)
			{
				VectorItemsNum(_player->m_hand[suit], (size_t*)&nOfCards);
				
				if(nOfCards != 0)
				{
					VectorDelete(_player->m_hand[suit], &cardRank);
					VectorAdd(_trick->m_table, CardsGetId(suit, cardRank));
					break;
				}
				++suit;
			}
		}
		
		else
		{
			
			VectorGet(_trick->m_table, 0, &cardId);
			suit = CardsGetSuit(cardId);
			while(count < SUI_NUM)
			{
				VectorItemsNum(_player->m_hand[(suit + count) % SUI_NUM], (size_t*)&nOfCards);
				if(nOfCards != 0)
				{
					VectorDelete(_player->m_hand[(suit + count) % SUI_NUM], &cardRank);
					VectorAdd(_trick->m_table, CardsGetId((suit + count) % SUI_NUM, cardRank));
					break;
				}
				++count;
			}
		}
	}
	
	else
	{
	
	}
	
	return ERR_OK;
}
/*****************
PlayerGetTrick
*****************/
/*
	The function add the cards from the trick table to the player trick vector, add one to the numer of takes and initialize the trick
*/
ADTErr PlayerGetTrick(Player* _player, Trick* _trick)
{
	int i, card;
	
	if(IS_INVALID(_player) || _trick == NULL) return ERR_NOT_INITIALIZED;
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		VectorDelete(_trick->m_table, &card);
		VectorAdd(_player->m_tricks, card);
	}
	_player->m_nOfTakes += 1;
	return ERR_OK;
}

/*****************
PlayersEmptyHands
*****************/
/*
	The function add the cards from the trick table to the player trick vector, add one to the numer of takes and initialize the trick
*/
ADTErr PlayersEmptyHands(Player** _players, Deck* _deck)
{
	int i, j, nOfCards, card;
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		if(IS_INVALID(_players[i]) || _deck == NULL) return ERR_NOT_INITIALIZED;
	}
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		VectorItemsNum(_players[i]->m_tricks, (size_t*)&nOfCards);
		
		for(j = 0 ; j < nOfCards ; ++j)
		{
			VectorDelete(_players[i]->m_tricks, &card);
			DeckTakeCard(_deck, card);
		}
	}
	return ERR_OK;
}




