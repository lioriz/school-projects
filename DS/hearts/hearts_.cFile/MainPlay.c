#include <stdio.h>

#include "mu_test.h"
#include "Game.h"

/*********************
cards_create
*********************/

/**cards_create**/
UNIT(cards_create)
	Cards* cards;
	cards = CardsCreate();
	ASSERT_THAT(cards != NULL);
	CardsPrint(cards);
	CardsDestroy(cards);
END_UNIT

/***************************************************/

TEST_SUITE(framework test)

	TEST(cards_create)
	
END_SUITE


