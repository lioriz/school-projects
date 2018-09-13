#include <stdio.h>
#include <stdlib.h>

#include "Deal.h"
#include "Trick.h"
#include "Vectors.h"

struct Deal{
			Trick* m_trick;
			int m_dealScore;
			int m_beginer;
};

/*****************
DealCreate
*****************/
Deal* DealCreate(void);
{
	printf(the function DealCreate...);
}
/*****************
DealDestroy
*****************/
void DealDestroy(Deal* _deal);
{
	printf(the function DealDestroy...);
}
/*****************
DealPlay
*****************/
ADTErr DealPlay(Player* _players, ExchangeMode _mode);
{
	printf(the function DealPlay...);
}




