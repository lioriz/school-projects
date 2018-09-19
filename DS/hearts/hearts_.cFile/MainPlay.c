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
/*********************
deck_shuffle
*********************/

/**deck_shuffle**/
UNIT(deck_shuffle)
	Deck* deck = NULL;
	Cards* cards;
	Vector* cardsVec;
	ASSERT_THAT(DeckShuffle(deck) == ERR_NOT_INITIALIZED);
	cards = CardsCreate();
	cardsVec = CardsGiveVector(cards);
	deck = DeckCreate(cardsVec);
	ASSERT_THAT(deck != NULL);
	ASSERT_THAT(DeckShuffle(deck) == ERR_OK);
	DeckPrint(deck);
	DeckDestroy(deck);
END_UNIT

UNIT(game_tst)

	Game* game;
	game = GameCreate();
	GamePlay(game);
	GameDestroy(game);

END_UNIT

/***************************************************/

TEST_SUITE(framework test)

	TEST(cards_create)
	TEST(deck_shuffle)
	TEST(game_tst)
	
END_SUITE


