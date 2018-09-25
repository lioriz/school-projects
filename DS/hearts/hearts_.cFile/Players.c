#include <stdio.h>
#include <stdlib.h>

#include "Players.h"
#include "Sorting.h"
#include "TTY.h"

#define IS_INVALID(S) ((S) == NULL || (S)->m_magic != MAGIC)
#define MAGIC 0xfae00fae00fae000

static char* SUIT[] = { CHR_CLUB, CHR_DIAMOND, CHR_SPADE, CHR_HEART};
static char* RANK[] = {"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
static char* COLOR[] = {TXT_NORMAL, TXT_RED};

struct Player{
				size_t m_magic;
				char* m_name;/*the name of the player*/
				PlayerType m_type;/*the type of the player- robot/player*/
				Vector** m_hand;/*the players cards*/
				Vector* m_tricks;/*the tricks that the player took*/
				int m_nOfTakes;/*the number of times the plyer took the trick*/
};

/*****************
Acsending
*****************/
/*
sorting function
*/
static int Acsending(int _first, int _second)
{
	return _second - _first;
}

/*****************
IsExist
*****************/
/*
The function receive the deal, suit and rank as an input, return 1 if the card exist in the hand and 0 if not. 
*/
static int IsExist(Player* _player, CardsSuits _suit, CardsRank _rank)
{
	int i, cardRank, exist = 0;
	size_t nOfCards;
	
	VectorItemsNum(_player->m_hand[_suit], &nOfCards);
	
	for(i = 0 ; i < nOfCards ; ++i)
	{
		VectorGet(_player->m_hand[_suit], i, &cardRank);
		
		if(cardRank == _rank) exist = 1;
	}
	
	return exist;
}
/*****************
HandDeleteCard
*****************/
/*
The function receive the hand suit and rank, return ERR_OK if the card was found and deleted and ERR_NOT_FOUND if the card was not found. 
*/
ADTErr HandDeleteCard(Vector* _hand, CardsRank _rank)
{
	int cardRank, found = 0;
	size_t i, nOfCards;
	
	VectorItemsNum(_hand, &nOfCards);
	
	for(i = 0 ; i < nOfCards ; ++i)
	{
		VectorGet(_hand, i, &cardRank);
		if(cardRank == _rank)
		{
			for(i += 1 ; i < nOfCards ; ++i)
			{
				VectorGet(_hand, i, 	&cardRank);
				VectorSet(_hand, i - 1, cardRank);
			}
			VectorDelete(_hand, &cardRank);
			found = 1;
			break;
		}
	}
	return (found == 1) ? ERR_OK : ERR_NOT_FOUND;
}

/*****************
HumanPlay
*****************/
/*
The function calls the player to play, receive the player, trick and flag (_first) that sign if this is the first trick, check if the card is legal and put it in the trick.
*/

void HumanPlay(Player* _player, Trick* _trick, int _first)
{
	int i, cardSuit = SUI_CLUBS, cardRank, cardId, legal = 0;
	size_t  nOfCards;
	size_t nOfCardsSpade, nOfCardsClubs, nOfCardsDiamonds;
	
	VectorItemsNum(_trick->m_table, &nOfCards);
	
	printf("\nYou are #%lu player for the trick, your cards are:\n\n", nOfCards + 1);
	
	for(i = 0 ; i < SUI_NUM ; ++i)
	{
		CardsHandPrint(i, _player->m_hand[i]);
	}
	
	printf("\nThe cards in the trick are:\n\n");
	CardsVectorPrint(_trick->m_table);
	printf("\n");
	
	if(nOfCards == 0)/*the first player of the trick*/
	{
		if(_first == 1)/*if it is the first trick of the round*/
		{
			printf("You will put the two of club.\n");
			
			HandDeleteCard(_player->m_hand[SUI_CLUBS], RNK_TWO);
			VectorAdd(_trick->m_table, CardsGetId(SUI_CLUBS, RNK_TWO));
		}
		else/*not the first trick of the round*/
		{
			do
			{
				printf("\nPlease pick suit, club = 1, diamond = 2, spade = 3, heart = 4.\n");
				scanf("%d", &cardSuit);
				cardSuit -= 1;
				
				if(cardSuit < 0 || cardSuit > 3)
				{
					printf("You Picked illegal suit.\n");
					continue;
				}
				
				printf("You picked %s%s%s.\n", COLOR[cardSuit % 2], SUIT[cardSuit], COLOR[0]);

				if(cardSuit == SUI_HEARTS && _trick->m_wasHeart == 0)/*check if the suit is heart and the heart was not broken. If it is, check if the player have cards in the other suits*/
				{
					VectorItemsNum(_player->m_hand[SUI_CLUBS], &nOfCardsClubs);
					VectorItemsNum(_player->m_hand[SUI_DIMONDS], &nOfCardsDiamonds);
					VectorItemsNum(_player->m_hand[SUI_SPADES], &nOfCardsSpade);
					
					if(nOfCardsClubs || nOfCardsDiamonds || nOfCardsSpade)
					{
						printf("You Picked illegal suit, cant pick heart if the hearts was not broken.\n");
						continue;
					}			
				}
				
				VectorItemsNum(_player->m_hand[cardSuit], &nOfCards);			
				
				if(nOfCards == 0) 
				{
					printf("You do not have cards from this suit\n");
					continue;
				}
				
				legal = 1;
								
			}while(!legal);
			
			legal = 0;
			
			do
			{
				printf("\nPlease pick rank, from 2 to 14 (A).\n");
				scanf("%d", &cardRank);
				cardRank -= 2;
				
				if(cardRank < 0 || cardRank > 12)
				{
					printf("You Picked illegal rank.\n");
					continue;
				}
				
				printf("You picked:     %s%s%s%s.\n", COLOR[cardSuit % 2], RANK[cardRank], SUIT[cardSuit], COLOR[0]);
				
				if(HandDeleteCard(_player->m_hand[cardSuit], cardRank) != ERR_OK)
				{
					printf("You do not have cards from this rank.\n");
					continue;
				}
				
				legal = 1;
			}while(!legal);
			
			VectorAdd(_trick->m_table, CardsGetId(cardSuit, cardRank));
		}
	}
	else/*not the first player of the trick*/
	{
		do
		{
			printf("\nPlease pick suit, club = 1, diamond = 2, spade = 3, heart = 4.\n");
			scanf("%d", &cardSuit);
			cardSuit -= 1;
			
			if(cardSuit < 0 || cardSuit > 3)
			{
				printf("You Picked illegal suit.\n");
				continue;
			}
			
			printf("You picked %s%s%s.\n", COLOR[cardSuit % 2], SUIT[cardSuit], COLOR[0]);
			
			VectorGet(_trick->m_table, 0, &cardId);
			
			if(cardSuit != CardsGetSuit(cardId))/*check if the suit it similar to the first player suit. If it is not, check if the player have cards in the suits*/
			{
				VectorItemsNum(_player->m_hand[CardsGetSuit(cardId)], &nOfCards);
				
				if(nOfCards)
				{
					printf("You Picked illegal suit, you must pick the suit as the first player of the trick.\n");
					continue;
				}
			}
			
			if(cardSuit == SUI_HEARTS && _first)/*check if the suit is heart. If it is, check if the player have cards in the other suits*/
			{
				VectorItemsNum(_player->m_hand[SUI_CLUBS], &nOfCardsClubs);
				VectorItemsNum(_player->m_hand[SUI_DIMONDS], &nOfCardsDiamonds);
				VectorItemsNum(_player->m_hand[SUI_SPADES], &nOfCardsSpade);
				
				if(nOfCardsClubs || nOfCardsDiamonds || nOfCardsSpade)
				{
					printf("You Picked illegal suit, can not pick heart in the first trick.\n");
					continue;
				}
			}
			
			VectorItemsNum(_player->m_hand[cardSuit], &nOfCards);			
			
			if(nOfCards == 0) 
			{
				printf("You do not have cards from this suit\n");
				continue;
			}
			
			legal = 1;
							
		}while(!legal);
		
		legal = 0;
		
		do
		{
			printf("\nPlease pick rank, from 2 to 14 (A).\n");
			scanf("%d", &cardRank);
			cardRank -= 2;
			
			if(cardRank < 0 || cardRank > 12)
			{
				printf("You Picked illegal rank.\n");
				continue;
			}
			
			if(cardSuit == SUI_SPADES && cardRank == RNK_Q && _first)/*check if the card is queen of spade, can not pick the queen of spade in the first trick*/
			{
				printf("You Picked illegal rank, cant pick queen of spade on the first trick.\n");
				continue;
			}
			
			printf("You picked %s%s %s%s.\n", COLOR[cardSuit % 2], SUIT[cardSuit], RANK[cardRank], COLOR[0]);
			
			if(HandDeleteCard(_player->m_hand[cardSuit], cardRank) != ERR_OK)
			{
				printf("You do not have cards from this rank.\n");
				continue;
			}
			
			legal = 1;
		}while(!legal);	
		
		VectorAdd(_trick->m_table, CardsGetId(cardSuit, cardRank));		
	}
	
}
/*****************
PlayNotFirst
*****************/
void	PlayPlayNotFirstCard(Player* _player, Trick* _trick, int _first)
{
	int i, cardSuit, cardFirstSuit, cardRank, suitToGive, maxRank, cardId, firstCard, found = 0;
	size_t  nOfCards;
	
	VectorGet(_trick->m_table, 0, &firstCard);
	
	cardFirstSuit = CardsGetSuit(firstCard);
	
	VectorItemsNum(_player->m_hand[cardFirstSuit], &nOfCards);
	
	if(nOfCards)/*if the robot has cards from the suit of the first card in the trick*/
	{
		maxRank = CardsGetRank(firstCard);
		
		VectorItemsNum(_trick->m_table, &nOfCards);
		
		for(i = 1 ; i < nOfCards ; ++i)/*find the max rank of the suit in the trick*/
		{
			VectorGet(_trick->m_table, i, &cardId);
			
			cardRank = CardsGetRank(cardId);
			cardSuit = CardsGetSuit(cardId);
			
			if(cardRank > maxRank && cardSuit == cardFirstSuit) 
			{
				maxRank = cardRank;
			}
		}
		
		for(i = maxRank - 1 ; i >= 0 ; --i)/*find the highest rank in the robot hand that is lower then the max rank in the trick*/
		{
			if(HandDeleteCard(_player->m_hand[cardFirstSuit], i) == ERR_OK)
			{
				found = 1;
				cardRank = i;
				break;
			}
		}
		
		for(i = maxRank + 1 ; i < NUM_OF_RANKS && !found ; ++i)/*if not found, find the the lowest rank in the robot hand that is higher then the max rank in the trick*/
		{
			if(HandDeleteCard(_player->m_hand[cardFirstSuit], i) == ERR_OK) 
			{
				cardRank = i;	
				break;
			}
		}
		
		VectorAdd(_trick->m_table, CardsGetId(cardFirstSuit, cardRank));
	}	
	else/*if the robot has no cards from the first card suit, take the highest rank from the other suits*/
	{
		maxRank = -1;/*lower then min rank*/
		
		for(cardSuit = 0 ; cardSuit < SUI_HEARTS + !_first ; ++cardSuit)/*can not play heart in the first trick*/
		{
			VectorItemsNum(_player->m_hand[cardSuit], &nOfCards);
			
			if(nOfCards)
			{
				VectorGet(_player->m_hand[cardSuit], nOfCards - 1, &cardRank);
				
				if(cardSuit == SUI_SPADES && cardRank == RNK_Q && _first)/*can not play queen of spade in the first trick*/
				{
					 if(nOfCards == 1) continue;/*if the only rank in spade is queen continue*/
					 
					 VectorGet(_player->m_hand[cardSuit], nOfCards - 2, &cardRank);
				}
				
				if(cardRank > maxRank)
				{
					maxRank = cardRank;	
					suitToGive = cardSuit;
				} 
			}
		}
		
		VectorDelete(_player->m_hand[suitToGive], &maxRank);
		VectorAdd(_trick->m_table, CardsGetId(suitToGive, maxRank));
	}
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
	The function receive the player and card id as input, add to hand suit vector according to the card suit and sort the vector.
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
	The function receive player and pionter to card id, delete card from the hand and return it to the pointer.
*/
ADTErr PlayerGiveCard(Player* _player, int* _cardId)
{
	int i, legal = 0, minNumOfCards = NUM_OF_RANKS, cardSuit, cardRank;
	size_t nOfCards; 	
	
	if(IS_INVALID(_player) || _cardId == NULL) return ERR_NOT_INITIALIZED;
	
	if((_player->m_type == robot))/*the robot pick the suit with the least cards*/
	{
		for(i = 0 ; i < SUI_NUM ; ++i)
		{
			VectorItemsNum(_player->m_hand[i], &nOfCards);
			
			if(nOfCards > 0 && nOfCards <= minNumOfCards)
			{
				minNumOfCards = nOfCards;
				cardSuit = i;
			}
		}
		
		VectorDelete(_player->m_hand[cardSuit], &cardRank);
		
		*_cardId = CardsGetId(cardSuit, cardRank);
	}
	else/*if the player is human*/
	{
		printf("\nYour cards are:\n\n");
		
		for(i = 0 ; i < SUI_NUM ; ++i)
		{
			CardsHandPrint(i, _player->m_hand[i]);
		}
		printf("\n");
		
		printf("Pleas give card to exchange.\n");
		
		do
		{
			printf("\nPlease pick suit, club = 1, diamond = 2, spade = 3, heart = 4.\n");
			scanf("%d", &cardSuit);
			cardSuit -= 1;
			
			if(cardSuit < 0 || cardSuit > 3)
			{
				printf("You Picked illegal suit.\n");
				continue;
			}
			
			printf("You picked %s%s%s.\n", COLOR[cardSuit % 2], SUIT[cardSuit], COLOR[0]);
			
			VectorItemsNum(_player->m_hand[cardSuit], &nOfCards);			
			
			if(nOfCards == 0) 
			{
				printf("You do not have cards from this suit\n");
				continue;
			}
			
			legal = 1;
							
		}while(!legal);
		
		legal = 0;
		
		do
		{
			printf("\nPlease pick rank, from 2 to 14 (A).\n");
			scanf("%d", &cardRank);
			cardRank -= 2;
			
			if(cardRank < 0 || cardRank > 12)
			{
				printf("You Picked illegal rank.\n");
				continue;
			}
			
			printf("You picked %s%s %s%s.\n", COLOR[cardSuit % 2], SUIT[cardSuit], RANK[cardRank], COLOR[0]);
			
			if(HandDeleteCard(_player->m_hand[cardSuit], cardRank) != ERR_OK)
			{
				printf("You do not have cards from this rank.\n");
				continue;
			}
			
			legal = 1;
			
		}while(!legal);	

	*_cardId = CardsGetId(cardSuit, cardRank);	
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
	The function play the first trick of the round
	The first player play two of club
	The next players can play with any legal card except heart and Queen of spade
*/
ADTErr PlayerPlayFirst(Player* _player, Trick* _trick)
{
	size_t nOfCards;
	
	if(IS_INVALID(_player) || _trick == NULL) return ERR_NOT_INITIALIZED;
	
	VectorItemsNum(_trick->m_table, &nOfCards);

	if(_player->m_type == robot)
	{
		if(nOfCards == 0)/*first player of the trick*/
		{
			HandDeleteCard(_player->m_hand[SUI_CLUBS], RNK_TWO);
			VectorAdd(_trick->m_table, CardsGetId(SUI_CLUBS, RNK_TWO));
		}
		else/*not the first player of the trick*/
		{
			PlayPlayNotFirstCard(_player, _trick, 1);
		}
	}
	else
	{
		HumanPlay(_player, _trick, 1);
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
	int cardSuit, suitToGive, cardRank, minRank = NUM_OF_RANKS;
	size_t  nOfCards;
	
	if(IS_INVALID(_player) || _trick == NULL) return ERR_NOT_INITIALIZED;
	
	VectorItemsNum(_trick->m_table, &nOfCards);

	if(_player->m_type == robot)
	{
		if(nOfCards == 0)
		{
				
			for(cardSuit = 0 ; cardSuit < SUI_HEARTS + _trick->m_wasHeart; ++cardSuit)/*find the lowest rank in the hand, can not play heart until the heart is broken*/
			{
				VectorItemsNum(_player->m_hand[cardSuit], &nOfCards);
				
				if(nOfCards)
				{
					VectorGet(_player->m_hand[cardSuit], 0, &cardRank);
					
					if(cardRank < minRank)
					{
						minRank = cardRank;	
						suitToGive = cardSuit;
					} 
				}
			}
			
			HandDeleteCard(_player->m_hand[suitToGive], minRank);
			VectorAdd(_trick->m_table, CardsGetId(suitToGive, minRank));
			
		}
		else/*not the first player of the trick*/
		{
			PlayPlayNotFirstCard(_player, _trick, 0);
		}
	}			
	else
	{
		HumanPlay(_player, _trick, 0);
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
	int i, j, cardId;
	size_t nOfCards;
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		if(IS_INVALID(_players[i]) || _deck == NULL) return ERR_NOT_INITIALIZED;
	}
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		VectorItemsNum(_players[i]->m_tricks, &nOfCards);
		
		for(j = 0 ; j < nOfCards ; ++j)
		{
			VectorDelete(_players[i]->m_tricks, &cardId);
			DeckTakeCard(_deck, cardId);
		}
		
		_players[i]->m_nOfTakes = 0;
	}
	return ERR_OK;
}

/*****************
PlayersHandPrint
*****************/
void PlayersHandPrint(Player** _players)
{
	int i, j; 
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		printf("\nplayer %s hand is:\n", _players[i]->m_name);
		for(j = 0 ; j < SUI_NUM ; ++j)
		{
			CardsHandPrint(j, _players[i]->m_hand[j]);
		}
	}
}




