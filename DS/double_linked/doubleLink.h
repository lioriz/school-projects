#ifndef __DOUBLELINK_H__
#define __DOUBLELINK_H__
#include <stddef.h>
#include "ADTDefs.h"

typedef struct List List;
typedef struct Node Node;

List* ListCreate(void);
void ListDestroy(List* _list);

ADTErr ListPushHead(List* _list, int _data);
ADTErr ListPushfTail(List* _list, int _data);
ADTErr ListPopHead(List* _list, int* _data);
ADTErr ListPopTail(List* _list, int* _data);
size_t ListCountItems(List* _list);

void ListPrint(List* _list);


#endif /*__DOUBLELINK_H__*/
