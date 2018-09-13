#ifndef __DEAL_H__
#define __DEAL_H__

#include "ADTDefs.h"
#include "Players.h"


typedef struct Deal Deal;
typedef enum ExchangeMode ExchangeMode;

Deal* DealCreate(void);
void DealDestroy(Deal* _deal);
ADTErr DealPlay(Player* _player1, Player* _player2, Player* _player3, Player* _player4, ExchangeMode _mode);


#endif /*__DEAL_H__*/
