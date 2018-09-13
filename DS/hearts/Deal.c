#include <stdio.h>
#include <stdlib.h>

#include "Deal.h"
#include "Vectors.h"

struct Deal{
			player* m_players;
			Trick* m_trick;
			int m_dealScore;
			int m_beginer;
};

/*****************
DealCreate
*****************/
/*
	create the deal, the trick
*/
Deal* DealCreate(player* _players);
{
	printf(the function DealCreate...);
}
/*****************
DealDestroy
*****************/
/*
	destroy the deal
*/
void DealDestroy(Deal* _deal);
{
	printf(the function DealDestroy...);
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
ADTErr DealPlay(ExchangeMode _mode, int* _score);
{
	printf(the function DealPlay...);
}




