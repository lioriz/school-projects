#include <stdio.h>
#include <stdlib.h>

#include "Deal.h"

struct Deal{
			player* m_players;/*pointer to the players of the game*/
			Trick* m_trick;/*the trick of the round*/
			int* m_dealScore;/*array of the players score inthe deal*/
			int m_beginer;/*the index of the beginner in the players array*/
};

/*****************
DealCreate
*****************/
/*
	create the deal
	create the trick
*/
Deal* DealCreate(player* _players)
{
	printf(the function DealCreate...);
}
/*****************
DealDestroy
*****************/
/*
	destroy the deal
	destroy the trick
*/
void DealDestroy(Deal* _deal)
{
	printf(the function DealDestroy...);
}

/*****************
DealDeal
*****************/
/*
 	deal the cards to the players
 */
ADTErr DealDeal(Deck* _deck)
{
	
}

/*****************
DealPlay
*****************/
/*
	exchange the cards
	decide which plaeyer start
	start the trick
	decide who is the winner
	the winner start the next trick
	loop of 13 tricks
	update the game score
	
*/
ADTErr DealPlay(ExchangeMode _mode, int* _score)
{
	printf(the function DealPlay...);
}




