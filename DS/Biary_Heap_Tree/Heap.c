#include <stdio.h>
#include <stdlib.h>

#include "Vector.h"
#include "Heap.h"

#define MAGIC 0xab6125fd
#define LEFT(I) (I) * 2 + 1
#define RIGHT(I) (I) * 2 + 2
#define PAPA(I) (((I) - 1) / 2) 
#define IS_NOT_EXIST(I) ((I) >= _heap->m_heapSize)
#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)

struct Heap
{
    size_t m_magic;
    Vector * m_vec;
    size_t m_heapSize;
};


static void Heapify(Heap* _heap, size_t _index);
static void HeapifyUp(Heap* _heap, size_t _index);
static void Swap(Heap* _heap, size_t _index_1, size_t _index_2);


/*****************
HeapBuild
******************/
Heap* HeapBuild(Vector* _vector)
{
	size_t itemNum;
	int i, status;
	Heap* heap;
	
	if(_vector == NULL)
	{
		return NULL;
	}

	status = VectorItemsNum(_vector, &itemNum);
	if(status != ERR_OK)
	{
		return NULL;
	}

	heap = (Heap*)malloc(sizeof(Heap));
	if(NULL == heap)
	{
		return NULL;
	}
	/*initialize the heap*/
	heap->m_vec = _vector;
	heap->m_heapSize = itemNum;
	/*sort the vector with the maximum element on the top*/
	for(i = PAPA(itemNum - 1) ; i >= 0 ; --i)
	{
		Heapify(heap, (size_t)i);
	}	
	heap->m_magic = MAGIC;
	return heap;
}
/*****************
Heapify
******************/
static void Heapify(Heap* _heap, size_t _index)
{
	int left, right, pap;
	
	if(IS_NOT_EXIST(LEFT(_index)))
	{
		return;
	}
	
	VectorGet(_heap->m_vec, _index, &pap);
	VectorGet(_heap->m_vec, LEFT(_index), &left);

	if(IS_NOT_EXIST(RIGHT(_index)))
	{
		if(left > pap)
		{
			Swap(_heap, _index, LEFT(_index));
		}
		return;
	}
	
	VectorGet(_heap->m_vec, RIGHT(_index), &right);
	/*TODO do it in one test*/
	if(left > right)
	{
		if(pap < left)
		{
			Swap(_heap, _index, LEFT(_index));
			Heapify(_heap, LEFT(_index));
			return; 
		}
	}
	else
	{
		if(pap < right)
		{
			Swap(_heap, _index, RIGHT(_index));
			Heapify(_heap, RIGHT(_index));			
			return; 
		}
	}
}
/*****************
swap
******************/
static void Swap(Heap* _heap, size_t _index_1, size_t _index_2)
{
	int item_1, item_2;
	VectorGet(_heap->m_vec, _index_1, &item_1);
	VectorGet(_heap->m_vec, _index_2, &item_2);
	VectorSet(_heap->m_vec, _index_1, item_2);
	VectorSet(_heap->m_vec, _index_2, item_1);
}
/*****************
HeapDestroy
******************/
void HeapDestroy(Heap* _heap)
{
	if(! IS_INVALID(_heap))
	{
		_heap->m_magic = -1;
		free(_heap);
		_heap = NULL;
	}
}
/*****************
HeapInsert
******************/
ADTErr HeapInsert(Heap* _heap, int _element)
{
	int status;
	if(IS_INVALID(_heap))
	{
		return ERR_NOT_INITIALIZED;
	}
	status = VectorAdd(_heap->m_vec, _element);
	if(status != ERR_OK)
	{
		return status;
	}
	/* vector is from 0, hence post increment */
	HeapifyUp(_heap, _heap->m_heapSize++);

	return ERR_OK;
}
/*****************
HeapifyUp
******************/
void HeapifyUp(Heap* _heap, size_t _index)
{
	int  pap, element;
	size_t i_pap = PAPA(_index);
	
	if(_index == 0)
	{
		return;
	}
	VectorGet(_heap->m_vec, i_pap, &pap);
	VectorGet(_heap->m_vec, _index, &element);
	if(pap < element)
	{
		VectorSet(_heap->m_vec, i_pap,  element);
		VectorSet(_heap->m_vec, _index, pap);
		HeapifyUp(_heap, i_pap);
	}
}
/*****************
HeapMax
******************/
ADTErr HeapMax(const Heap* _heap, int *_element)
{
	if(IS_INVALID(_heap) || NULL == _element)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_heap->m_heapSize == 0)
	{
		return ERR_UNDERFLOW;
	}
	VectorGet(_heap->m_vec, 0, _element);
	return ERR_OK;
}
/*****************
HeapExtractMax
******************/
ADTErr HeapExtractMax(Heap* _heap, int *_element)
{
	int last;
	/*TODO first = 0, as macro*/
	if(IS_INVALID(_heap) || NULL == _element)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_heap->m_heapSize == 0)
	{
		return ERR_UNDERFLOW;
	}
	
	VectorGet(_heap->m_vec, 0, _element);
	VectorDelete(_heap->m_vec, &last);
	VectorSet(_heap->m_vec, 0, last);
	--_heap->m_heapSize;
	
	Heapify(_heap, 0);
	return ERR_OK;
}
/*****************
HeapSize
******************/
int HeapSize(const Heap* _heap)
{
	if(IS_INVALID(_heap))
	{
		return -1;
	}
	return _heap->m_heapSize;
}
/*****************
HeapPrint
******************/
void HeapPrint(const Heap* _heap)
{
	int i, element;
	if(IS_INVALID(_heap))
	{
		return;
	}
	for(i = 0 ; i < _heap->m_heapSize ; ++ i)
	{
		VectorGet(_heap->m_vec, (size_t)i, &element);
		printf("%d ", element);
	}
	printf("\n");
}







