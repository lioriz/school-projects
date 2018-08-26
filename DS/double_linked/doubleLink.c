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
/*TODO side function is empty*/
/***********************************************
ListPush
************************************************/
ADTErr ListPush(Node* _before, Node* _node)
{
	if(_before == NULL || _node == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	_node->m_prev = _before;
	_node->m_next = _before->m_next;
	_before->m_next->m_prev = _node ;
	_before->m_next = _node;
	return ERR_OK;
}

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
Node* NodeCreate(int _data)
{ 
	Node* node = malloc(24);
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
************************************************//*TODO side function for push with one verible*/
ADTErr ListPushHead(List* _list, int _data)
{
	Node* node;
	if(IS_INVALID(_list))
	{
		return ERR_NOT_INITIALIZED;
	}
	node = NodeCreate(_data);
	if(node == NULL)
	{
		return ERR_ALLOCATION_FAILED;
	}
	return ListPush(&_list->m_head, node); 
}
/***********************************************
ListPushfTail
************************************************/
ADTErr ListPushfTail(List* _list, int _data)
{
	Node* node;
	if(IS_INVALID(_list))
	{
		return ERR_NOT_INITIALIZED;
	}
	node = NodeCreate(_data);
	if(node == NULL)
	{
		return ERR_ALLOCATION_FAILED;
	}
	return ListPush(_list->m_tail.m_prev, node); 
}
/***********************************************
ListPopHead
************************************************//*TODO side function for pop with one verible*/
ADTErr ListPopHead(List* _list, int* _data)
{
	Node* node_tmp = NULL;
	if(IS_INVALID(_list) || _data == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_list->m_head.m_next == &_list->m_tail)
	{
		return ERR_UNDERFLOW;
	}
	*_data = _list->m_head.m_next->m_data;
	node_tmp = _list->m_head.m_next;
	_list->m_head.m_next = _list->m_head.m_next->m_next;
	_list->m_head.m_next->m_prev = &_list->m_head;
	free(node_tmp);
	return ERR_OK;
}
/***********************************************
ListPopTail
************************************************/
ADTErr ListPopTail(List* _list, int* _data)
{
	Node* node_tmp = NULL;
	if(IS_INVALID(_list) || _data == NULL)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_list->m_head.m_next == &_list->m_tail)
	{
		return ERR_UNDERFLOW;
	}
	*_data = _list->m_tail.m_prev->m_data;
	node_tmp = _list->m_tail.m_prev;
	_list->m_tail.m_prev = _list->m_tail.m_prev->m_prev;
	_list->m_tail.m_prev->m_next = &_list->m_tail;
	free(node_tmp);
	return ERR_OK;
}
/***********************************************
ListCountItems
************************************************/
size_t ListCountItems(List* _list)
{
	size_t count = 0;
	Node* node_tmp;
	if(IS_INVALID(_list))
	{
		return 0;
	}
	node_tmp = _list->m_head.m_next;
	while(node_tmp != &_list->m_tail)
	{
		 ++ count;
		 node_tmp = node_tmp->m_next;
	}
	return count; 
}
/***********************************************
ListPrint
************************************************/
void ListPrint(List* _list)
{
	int count = 0;
	Node* node_tmp;
	if(IS_INVALID(_list))
	{
		printf("the list is null\n");
		return;
	}
	node_tmp = _list->m_head.m_next;
	while(node_tmp != &_list->m_tail)
	{
		 ++ count;
		 printf("item %d is %d.\n", count, node_tmp->m_data);
		 node_tmp = node_tmp->m_next;
	}
	printf("the list is over number of nodes is %d\n", count);

}






