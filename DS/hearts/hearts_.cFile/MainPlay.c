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
/*********************
hand_print
*********************/
UNIT(hand_print)
	Deck* deck = NULL;
	Cards* cards;
	Deal* deal;
	Player* players[NUM_OF_PLAYERS];
	Vector* cardsVec;
	int i;
	
	for(i = 0 ; i< NUM_OF_PLAYERS ; ++i)
	{
		players[i] = PlayerCreate("aba", robot);
	}
	cards = CardsCreate();
	CardsPrint(cards);
	cardsVec = CardsGiveVector(cards);
	deck = DeckCreate(cardsVec);
	deal = DealCreate(players);
	
	DeckShuffle(deck);
	CardsPrint(cards);
	
	DealDeal(deal, deck);
	PlayersHandPrint(players);
	
	DeckDestroy(deck);
	DealDestroy(deal);
	CardsDestroy(cards);
	
	for(i = 0 ; i < NUM_OF_PLAYERS ; ++i)
	{
		PlayerDestroy(players[i]);
	}
	
	
END_UNIT

/*********************
card_id_test
*********************/
UNIT(card_id_test)
	int cardId;
	
	for(cardId = 0 ; cardId < NUM_OF_CARDS ; ++cardId)
	{
		printf("cardId- %d, cardSuit- %d, cardRank- %d, CardsGetId- %d.\n\n\n", cardId, CardsGetSuit(cardId), CardsGetRank(cardId), CardsGetId(CardsGetSuit(cardId), CardsGetRank(cardId)));
	}
	
	
END_UNIT



/*********************
game_tst
*********************/
UNIT(game_tst)

	Game* game;
	game = GameCreate();
	GamePlay(game);
	GameDestroy(game);

END_UNIT

/***************************************************/

TEST_SUITE(framework test)

	IGNORE_TEST(cards_create)
	IGNORE_TEST(deck_shuffle)
	IGNORE_TEST(card_id_test)
	IGNORE_TEST(hand_print)
	TEST(game_tst)
	
END_SUITE


