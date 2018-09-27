#include <stdio.h>
#include <stdlib.h>

#include "list.h"
#include "list_itr.h"

#define MAGIC 0x562efd78
#define IS_INVALID(LIST) ((LIST) == NULL || (LIST)->m_magic != MAGIC)


struct Node
{
	void* m_item;
	Node* m_next;
	Node* m_prev;
};

struct List
{
	int m_magic;
	Node m_head;
	Node m_tail;
};


/***********************************************
NodeCreate
************************************************/
Node* NodeCreate(void* _item)
{ 
	Node* node = malloc(sizeof(Node));
	
	if(node == NULL)
	{
		return NULL;
	}
	
	node->m_item = _item;
	
	return node;
}
/***********************************************
ListClean
************************************************/
void ListClean(Node* _head, Node* _tail, void (*_elementDestroy)(void* _item))
{
	if(_head->m_next == _tail)
	{
		free(_head);
		return;
	}
	ListClean(_head->m_next, _tail, _elementDestroy);
	free(_head);
}
/***********************************************
ListPush
************************************************/
List_Result ListPush(Node* _before, Node* _node)
{
	_node->m_prev = _before;
	_node->m_next = _before->m_next;
	_before->m_next->m_prev = _node ;
	_before->m_next = _node;
	
	return LIST_SUCCESS;
}
/***********************************************
ListPop
************************************************/
List_Result ListPop(Node* _before, void** _pItem)
{
	Node* node;
	
	node = _before->m_next;
	*_pItem = node->m_item;
	
	node->m_next->m_prev = _before;
	_before->m_next = node->m_next;
	
	free(node);
	
	return LIST_SUCCESS;
}

/*********************************************************************/
/*****************
List_Create
*****************/
List* List_Create(void)
{
	List* list = malloc(sizeof(List));
	
	if(list == NULL)
	{
		return NULL;
	}
	
	list->m_head.m_next = &list->m_tail;
	list->m_head.m_prev = NULL;
	list->m_tail.m_next = NULL;
	list->m_tail.m_prev = &list->m_head;
	
	list->m_magic = MAGIC;
	
	return list;
}
/*****************
List_Destroy
*****************/
void List_Destroy(List** _pList, void (*_elementDestroy)(void* _item));

/*****************
List_PushHead
*****************/
List_Result List_PushHead(List* _list, void* _item)
{
	Node* node;
	
	if(IS_INVALID(_list))
	{
		return LIST_UNINITIALIZED_ERROR;
	}
	
	if(_item == NULL)
	{
		return LIST_NULL_ELEMENT_ERROR;
	}
	
	node = NodeCreate(_item);
	if(node == NULL)
	{
		return LIST_ALLOCATION_ERROR;
	}
	
	return ListPush(&_list->m_head, node); 
}

/*****************
List_PushTail
*****************/
List_Result List_PushTail(List* _list, void* _item);

/*****************
List_PopHead
*****************/
List_Result List_PopHead(List* _list, void** _pItem)
{
	if(IS_INVALID(_list) || _pItem == NULL)
	{
		return LIST_UNINITIALIZED_ERROR;
	}
	
	if(_list->m_head.m_next == &_list->m_tail)
	{
		return LIST_UNDERFLOW_ERROR;
	}
	
	return ListPop(&_list->m_head, _pItem);
}

/*****************
List_PopHead
*****************/
List_Result List_PopTail(List* _list, void** _pItem);


/*****************
ListItr_Begin
*****************/
ListItr ListItr_Begin(const List* _list)
{
	return (IS_INVALID(_list)) ? NULL : _list->m_head.m_next;
}
/*****************
ListItr_End
*****************/
ListItr ListItr_End(const List* _list)
{
	return (IS_INVALID(_list)) ? NULL : (void*)_list->m_tail.m_prev;
}
/*****************
ListItr_Get
*****************/
void* ListItr_Get(ListItr _itr)
{
	return ((Node*)_itr)->m_item;
}












