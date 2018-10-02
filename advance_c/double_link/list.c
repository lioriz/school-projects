#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "list.h"
#include "list_itr.h"

#define MAGIC (void*)0xd62efd78
#define IS_INVALID(LIST) ((LIST) == NULL || (LIST)->m_head.m_item != MAGIC)


struct Node
{
	void* m_item;
	Node* m_next;
	Node* m_prev;
};

struct List
{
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
	if(_head == _tail)
	{
		return;
	}
 
 	ListClean(_head->m_next, _tail, _elementDestroy);

	if(_elementDestroy != NULL)
	{
		_elementDestroy(_head->m_item);
	}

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
	
	list->m_head.m_item = MAGIC;
	
	return list;
}
/*****************
List_Destroy
*****************/
void List_Destroy(List** _pList, void (*_elementDestroy)(void* _item))
{
	if(_pList == NULL || IS_INVALID(*_pList))
	{
		return;
	}
	
	ListClean((*_pList)->m_head.m_next, &(*_pList)->m_tail, _elementDestroy);
	
	(*_pList)->m_head.m_item = NULL;
	
	free(*_pList);	
	*_pList = NULL;
}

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
	
	node = NodeCreate(_item);/*TODO: create node inside list push*/
	if(node == NULL)
	{
		return LIST_ALLOCATION_ERROR;
	}
	
	return ListPush(&_list->m_head, node); 
}

/*****************
List_PushTail
*****************/
List_Result List_PushTail(List* _list, void* _item)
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
				
	return ListPush(_list->m_tail.m_prev, node); 
}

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
List_PopTail
*****************/
List_Result List_PopTail(List* _list, void** _pItem)
{
	if(IS_INVALID(_list) || _pItem == NULL)
	{
		return LIST_UNINITIALIZED_ERROR;
	}
	
	if(_list->m_head.m_next == &_list->m_tail)
	{
		return LIST_UNDERFLOW_ERROR;
	}
	
	return ListPop(_list->m_tail.m_prev->m_prev, _pItem);
}
/*****************
List_Size
*****************/
size_t List_Size(const List* _list)
{
	size_t size = 0;
	Node* node;
	
	if(IS_INVALID(_list))
	{
		return 0;
	}
	
	node = _list->m_head.m_next;
	
	while(node != &_list->m_tail)
	{
		++size;
		node = node->m_next;
	}
	
	return size;
}

/***************************************************************************
iterators
****************************************************************************/

/*****************
ListItr_Begin
*****************/
ListItr ListItr_Begin(const List* _list)
{
	return (IS_INVALID(_list)) ? NULL : (ListItr)_list->m_head.m_next;
}
/*****************
ListItr_End
*****************/
ListItr ListItr_End(const List* _list)
{
	return (IS_INVALID(_list)) ? NULL : (ListItr)&_list->m_tail;
}
/*****************
ListItr_Equals
*****************/
int ListItr_Equals(const ListItr _a, const ListItr _b)
{
	assert(_a != NULL && _b != NULL);
	return  (_a == _b);
}
/*****************
ListItr_Next
*****************/
ListItr ListItr_Next(ListItr _itr)
{
	return (_itr == NULL) ? NULL : 
		(((Node*)_itr)->m_next == NULL) ? _itr :							  (ListItr)(((Node*)_itr)->m_next);	
}
/*****************
ListItr_Prev
*****************/
ListItr ListItr_Prev(ListItr _itr)
{
	return (_itr == NULL) ? NULL : 
			(((Node*)_itr)->m_prev->m_prev == NULL) ? _itr :
					  (ListItr)(((Node*)_itr)->m_prev);	
}

/*****************
ListItr_Get
*****************/
void* ListItr_Get(ListItr _itr)
{
	return (_itr == NULL) ? NULL : ((Node*)_itr)->m_item;
}

/*****************
ListItr_Set
*****************//*add macro is tail*/
void* ListItr_Set(ListItr _itr, void* _element)
{
	void* elem;
	
	if(_itr == NULL || _element == NULL)
	{
		return NULL;
	}
	
	elem = ((Node*)_itr)->m_item; 	
	((Node*)_itr)->m_item = _element;
	
	return elem;
}
/*****************
ListItr_InsertBefore
*****************/
ListItr ListItr_InsertBefore(ListItr _itr, void* _element)
{
	Node *node;
	
	if(_itr == NULL || _element == NULL)
	{
		return NULL;
	}
	
	node = NodeCreate(_element);
	if(node == NULL)
	{
		return NULL;
	}
	
	ListPush(((Node*)_itr)->m_prev, node);
	
	return (ListItr)node;
}

/*****************
ListItr_Remove
*****************//*chack if not tail*/
void* ListItr_Remove(ListItr _itr)
{
	void* item;
	
	if(_itr == NULL)
	{
		return NULL;
	}
	
	ListPop(((Node*)_itr)->m_prev, &item);

	return item;
}








