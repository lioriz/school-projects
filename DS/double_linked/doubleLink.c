#include "doubleLink.h"
#include <stdio.h>
#include <stdlib.h>
#define MAGIC 83564827
#define IS_INVALID(V) (V == NULL || V->m_head.m_data != MAGIC)


struct Node
{
	int m_data;
	Node* m_next;
	Node* m_prev;
};

struct List
{
	Node m_head;
	Node m_tail;
};
/***********************************************
ListClean
************************************************/
void ListClean(Node* _head, Node* _tail)
{
	if(_head->m_next == _tail)
	{
		free(_head);
		return;
	}
	ListClean(_head->m_next, _tail);
	free(_head);
}
/***********************************************
NodeCreate
************************************************/
Node* NodeCreate(_data)
{ 
	Node* node = malloc(sizeof(node));
	if(node == NULL)
	{
		return NULL;
	}
	node->m_data = _data;
	return node;
}
/***********************************************
ListCreate
************************************************/
List* ListCreate(void)
{
	List* list_t = malloc(sizeof(List));
	if(list_t == NULL)
	{
		return NULL;
	}
	list_t->m_head.m_data = MAGIC;
	list_t->m_head.m_next = &list_t->m_tail;
	list_t->m_head.m_prev = NULL;
	list_t->m_tail.m_next = NULL;
	list_t->m_tail.m_prev = &list_t->m_head;
	return list_t;
}
/***********************************************
ListDestroy
************************************************/
void ListDestroy(List* _list)
{
	if(!IS_INVALID(_list))
	{
		if(_list->m_head.m_next != &_list->m_tail)
		{ 
			ListClean(_list->m_head.m_next, &_list->m_tail);
		}
		_list->m_head.m_data = 0;
		free(_list);
	}
}
/***********************************************
ListPushHead
************************************************/
ADTErr ListPushHead(List* _list, int _data)
{
	Node* node = NodeCreate(_data);
	if(IS_INVALID(_list) || node == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_list->m_head.m_next == &_list->m_tail)
	{
		node->m_next = &_list->m_tail;
		_list->m_tail.m_prev = node;
		return ERR_OK; 
	}
	node->m_next = _list->m_head.m_next;
	_list->m_head.m_next = node;
	node->m_prev = &_list->m_head;
	return ERR_OK; 
}
/***********************************************
ListPusfTail
************************************************/
ADTErr ListPusfTail(List* _list, int _data)
{
	Node* node = NodeCreate(_data);
	if(IS_INVALID(_list) || node == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_list->m_head.m_next == &_list->m_tail)
	{
		node->m_prev = &_list->m_head;
		_list->m_head.m_next = node;
		return ERR_OK; 
	}
	node->m_prev = _list->m_tail.m_prev;
	node->m_next = &_list->m_tail;
	_list->m_tail.m_prev = node;
	return ERR_OK;
}
/***********************************************
ListPopHead
************************************************/
ADTErr ListPopHead(List* _list, int* _data);
ADTErr ListPopTail(List* _list, int* _data);
size_t ListCountItems(List* _list);

void ListPrint(List* _list);
