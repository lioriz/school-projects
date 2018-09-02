#include "Vector.h"
#include "Heap.h"


#include <stdio.h>
#include <stdlib.h>

#define MAGIC 0xab6125fd
#define LEFT(I) (I) * 2 + 1
#define RIGHT(I) (I) * 2 + 2
#define PAP_R(I) ((I) / 2) - 1
#define PAP_L(I) ((I) / 2)
#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)

struct Heap
{
    Vector * m_vec;
    size_t m_heapSize;
    size_t m_magic;
};


void Heapify(Heap* _heap, size_t _index);
void swap(Heap* _heap, size_t _index_1, size_t _index_2);

/*****************
HeapBuild
******************/
Heap* HeapBuild(Vector* _vector)
{
	size_t itemNum, i;
	Heap* heap;
	/*check if the vector is initialized*/
	if(_vector == NULL)
	{
		return NULL;
	}
	/*alocation and alocation test*/
	heap = (Heap*)malloc(sizeof(Heap));
	if(NULL == heap)
	{
		return NULL;
	}
	/*initialize the heap*/
	heap->m_vec = _vector;
	VectorItemsNum(_vector, &itemNum);
	heap->m_heapSize = itemNum;
	/*sort the vector with the maximum element on the top*/
	for(i = (itemNum / 2) ; i >= 0 ; -- i)
	{
		Heapify(heap, i);
	}	
	heap->m_magic = MAGIC;
	return heap;
}
/*****************
Heapify
******************/
void Heapify(Heap* _heap, size_t _index)
{
	int left, right, pap;
	VectorGet(_heap->m_vec, _index, &pap);
	if(_index >= _heap->m_heapSize / 2)
	{
		return;
	}
	VectorGet(_heap->m_vec, LEFT(_index), &left);
	if((_index * 2 + 2) == _heap->m_heapSize)
	{
		if(left > pap)
		{
			swap(_heap, _index, LEFT(_index));
		}
		return;
	}
	VectorGet(_heap->m_vec, RIGHT(_index), &right);
	if(left > right)
	{
		if(pap < left)
		{
			swap(_heap, _index, LEFT(_index));
			Heapify(_heap, LEFT(_index));
			return; 
		}
	}
	else
	{
		if(pap < right)
		{
			swap(_heap, _index, RIGHT(_index));
			Heapify(_heap, RIGHT(_index));			
			return; 
		}
	}
}
/*****************
swap
******************/
void swap(Heap* _heap, size_t _index_1, size_t _index_2)
{
	int item_1, item_2;
	VectorGet(_heap->m_vec, _index_1, &item_1);
	VectorGet(_heap->m_vec, _index_2, &item_2);
	VectorSet(_heap->m_vec, _index_1, item_2);
	VectorSet(_heap->m_vec, _index_2, item_1);
	printf("swap\n");
}


void HeapDestroy(Heap* _heap);
ADTErr HeapInsert(Heap* _heap, int _element);
ADTErr HeapMax(const Heap* _heap, int *_element);
ADTErr HeapExtractMax(Heap* _heap, int *_element);
int HeapSize(const Heap* _heap);
void HeapPrint(const Heap* _heap);
