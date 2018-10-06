#include <stdio.h>
#include <stdlib.h>

#include "Heap.h"

#define MAGIC 0xfdadbeaf
#define UNMAGIC 0xdaedbeaf

#define LEFT(I) (I) * 2
#define RIGHT(I) (I) * 2 + 1
#define PAPA(I) (I) / 2 
#define IS_NOT_EXIST(I) ((I) > _heap->m_heapSize)
#define IS_UNINVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)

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
static void SingleLeaf(Heap* _heap, size_t _index)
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
static void DoubleLeaf(Heap* _heap, size_t _index)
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
		Heapify(heap, i);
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
	if(! IS_UNINVALID(*_heap))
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
static void HeapifyUp(Heap* _heap, size_t _index)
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
	if(IS_UNINVALID(_heap))
	{
		return HEAP_NOT_INITIALIZED;
	}
	
	if(_element == NULL)
	{
		return HEAP_ELEMENT_NOT_INITIALIZED;
	}
	
	status = Vector_Append(_heap->m_vec, _element);
	
	if(status != VECTOR_SUCCESS)
	{
		return HEAP_REALLOCATION_FAILED;
	}
	
	++_heap->m_heapSize;

	HeapifyUp(_heap, _heap->m_heapSize);

	return HEAP_SUCCESS;
}

/*****************
Heap_Peek
******************/
const void* Heap_Peek(const Heap* _heap)
{
	int status;
	void *item;
	
	if(IS_UNINVALID(_heap))
	{
		return NULL;
	}
	
	status = Vector_Get(_heap->m_vec, 1, &item);
	
	return (status == VECTOR_SUCCESS) ? (const void*)item : NULL;
}
/*****************
LeftShift
******************/
static void LeftShift(Vector* _vec)
{
	void* item;
	size_t i, nOfItems;
	
	nOfItems = Vector_Size(_vec);
	
	for(i = 2 ; i <= nOfItems ; ++i)
	{
		Vector_Get(_vec, i,		&item);
		Vector_Set(_vec, i - 1, item);
	}
	Vector_Remove(_vec, &item);
	
}

/*****************
Heap_Extract
******************/
void* Heap_Extract(Heap* _heap)
{
	int status;
	void* item;
	
	if(IS_UNINVALID(_heap))
	{
		return NULL;
	}
	
	status = Vector_Get(_heap->m_vec, 1, &item);
	
	if(status == VECTOR_SUCCESS)
	{
		LeftShift(_heap->m_vec);
		--_heap->m_heapSize;
		Heapify(_heap, 0);
	}
	else
	{
		item = NULL;
	}
	
	return item;
}
/*****************
Heap_Size
******************/
size_t Heap_Size(const Heap* _heap)
{
	if(IS_UNINVALID(_heap))
	{
		return 0;
	}
	
	return _heap->m_heapSize;
}
/*****************
Heap_ForEach
******************/
size_t Heap_ForEach(const Heap* _heap, ActionFunction _act, void* _context)
{
	size_t i;
	void* item;
	
	if(IS_UNINVALID(_heap) || _act == NULL)
	{
		return 0;
	}
	
	for(i = 1 ; i <= _heap->m_heapSize ; ++i)
	{
		Vector_Get(_heap->m_vec, i, &item);
		if(!_act(item, _context))
		{
			break;
		}
	}
	
	return (i <= _heap->m_heapSize) ? i : _heap->m_heapSize;
}

/*****************
swap
******************/
static void Swap(Heap* _heap, size_t _index_1, size_t _index_2)
{
	void *item_1, *item_2;
	Vector_Get(_heap->m_vec, _index_1, &item_1);
	Vector_Get(_heap->m_vec, _index_2, &item_2);
	Vector_Set(_heap->m_vec, _index_1, item_2);
	Vector_Set(_heap->m_vec, _index_2, item_1);
}
/*****************
Heap_Sort
******************/
void Heap_Sort(Vector* _vec, LessThanComparator _pfLess)
{
	size_t i;
	Heap* heap;
	
	if(_vec == NULL || _pfLess == NULL)
	{
		return;
	}
	
	heap = Heap_Build(_vec, _pfLess);
	Swap(heap, VECTOR_SRART, heap->m_heapSize);
	
	for(--heap->m_heapSize ; heap->m_heapSize > 0 ; --heap->m_heapSize)
	{
		for(i = PAPA(heap->m_heapSize) ; i > 0 ; --i)
		{
			Heapify(heap, i);
		}
		Swap(heap, VECTOR_SRART, heap->m_heapSize);
	}

	_vec = Heap_Destroy(&heap);	
}







