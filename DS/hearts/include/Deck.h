#ifndef __DECK_H__
#define __DECK_H__

#include "ADTDefs.h"
#include "Cards.h"


typedef struct Deck Deck;

Deck* DeckCreate(void);
void DeckDestroy(Deck* _deck);
ADTErr DeckSuffle(Cards* _cards);
ADTErr DeckDeal(Cards* _cards);

#endif /*__DECK_H__*/
