#ifndef __DEAL_H__
#define __DEAL_H__

#include "ADTDefs.h"
#include "Players.h"
#include "Deck.h"


typedef struct Deal Deal;
typedef enum ExchangeMode ExchangeMode;

Deal* DealCreate(void);
void DealDestroy(Deal* _deal);
ADTErr DealPlay(Player* _players, ExchangeMode _mode);


#endif /*__DEAL_H__*/
