#include <stdio.h>
#include <stdlib.h>

#include "Heap.h"
#include "ADTDefs.h"

#define MAGIC 0xfdadbeaf
#define UNMAGIC 0xdaedbeaf

#define LEFT(I) (I) * 2
#define RIGHT(I) (I) * 2
#define PAPA(I) (I) / 2 
#define IS_NOT_EXIST(I) ((I) > _heap->m_heapSize)
#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)

struct Heap
{
    size_t m_magic;
    Vector * m_vec;
    size_t m_heapSize;
    LessThanComparator m_less;
};
static void Heapify(Heap* _heap, size_t _index);

/*****************
SingleLeaf
******************/
void SingleLeaf(Heap* _heap, size_t _index)
{	
	void *left, *pap;

	Vector_Get(_heap->m_vec, _index,       &pap);
	Vector_Get(_heap->m_vec, LEFT(_index), &left);

	if(_heap->m_less(pap, left))
	{
		Vector_Set(_heap->m_vec, _index,       left);
		Vector_Set(_heap->m_vec, LEFT(_index), pap);
	}
}
/*****************
DoubleLeaf
******************/
void DoubleLeaf(Heap* _heap, size_t _index)
{
	void *left, *right, *exchange, *pap;
	size_t exchIndex;

	Vector_Get(_heap->m_vec, _index,        &pap);
	Vector_Get(_heap->m_vec, RIGHT(_index), &right);
	Vector_Get(_heap->m_vec, LEFT(_index),  &left);

	exchange =  (_heap->m_less(right, left)) ? left         : right;
	exchIndex = (_heap->m_less(right, left)) ? LEFT(_index) : RIGHT(_index);

	if(_heap->m_less(pap, exchange))
	{
		Vector_Set(_heap->m_vec, _index,	exchange);
		Vector_Set(_heap->m_vec, exchIndex, pap);
		
		Heapify(_heap, exchIndex);
		return; 
	}
}
/*****************
Heapify
******************/
static void Heapify(Heap* _heap, size_t _index)
{
	if(IS_NOT_EXIST(LEFT(_index)))
	{
		return;
	}

	if(IS_NOT_EXIST(RIGHT(_index)))
	{
		SingleLeaf(_heap, _index);
	}
	else
	{
		DoubleLeaf(_heap, _index);
	}
}

/*****************
Heap_Build
******************/
Heap* Heap_Build(Vector* _vector, LessThanComparator _pfLess)
{
	size_t itemNum;
	int i;
	Heap* heap;
	
	if(_vector == NULL || _pfLess == NULL)
	{
		return NULL;
	}

	heap = (Heap*)malloc(sizeof(Heap));
	if(NULL == heap)
	{
		return NULL;
	}
	
	itemNum = Vector_Size(_vector);

	heap->m_vec = _vector;
	heap->m_heapSize = itemNum;
	heap->m_less = _pfLess;

	for(i = PAPA(itemNum) ; i > 0 ; --i)
	{
		Heapify(heap, (size_t)i);
	}	

	heap->m_magic = MAGIC;
	
	return heap;
}
/*****************
Heap_Destroy
******************/
Vector* Heap_Destroy(Heap** _heap)
{
	Vector* vec = NULL;
	if(! IS_INVALID(*_heap))
	{
		vec = (*_heap)->m_vec;
		(*_heap)->m_magic = UNMAGIC;
		free(*_heap);
		*_heap = NULL;
	}
	return vec;
}
/*****************
HeapifyUp
******************/
void HeapifyUp(Heap* _heap, size_t _index)
{
	void *pap, *element;
	size_t i_pap;
	
	if(_index == 1)
	{
		return;
	}
	
	i_pap = PAPA(_index);

	Vector_Get(_heap->m_vec, i_pap, &pap);
	Vector_Get(_heap->m_vec, _index, &element);
	
	if(_heap->m_less(pap, element))
	{
		Vector_Set(_heap->m_vec, i_pap,  element);
		Vector_Set(_heap->m_vec, _index, pap);
		HeapifyUp(_heap, i_pap);
	}
}
/*****************
HeapInsert
******************/
Heap_ResultCode Heap_Insert(Heap* _heap, void* _element)
{
	int status;
	if(IS_INVALID(_heap))
	{
		return HEAP_NOT_INITIALIZED;
	}
	
	status = Vector_Append(_heap->m_vec, _element);
	
	if(status != ERR_OK)
	{
		return status;
	}
	
	++_heap->m_heapSize;

	HeapifyUp(_heap, _heap->m_heapSize);

	return HEAP_SUCCESS;
}








