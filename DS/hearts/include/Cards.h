#ifndef __CARDS_H__
#define __CARDS_H__

#include "ADTDefs.h"

typedef struct Cards Cards;
typedef enum CardsSuits CardsSuits;

ADTErr CardsGetSuit(int _cardId);
ADTErr CardsGetRank(int _cardId);
ADTErr CardsGetId(int _suit, int _rank);
ADTErr CardsInit(Cards* _cards);
void CardsPrint(int _cards, int _nOfCards);

#endif /*__CARDS_H__*/
