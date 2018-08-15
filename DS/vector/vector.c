#include "vector.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Vector
{
    int*    m_items;          /**< The items */	
    size_t  m_originalSize;   /**< original allocated space for items */
    size_t  m_allocatedSize;  /**< actual allocated space for items	*/
    size_t  m_nItems; 	      /**< actual number of items */
    size_t  m_blockSize;	  /**< the chunk size to be allocated when no space*/
};
/*********************/
/*VectorCreate*/
/*********************/

Vector* VectorCreate(size_t _initialSize, size_t _extensionBblockSize)
{
	Vector* vector_t=malloc(sizeof(Vector));
	if(!vector_t || !_initialSize || !_extensionBblockSize)
	{
		return NULL;
	}
	vector_t->m_items=malloc(_initialSize*sizeof(int));
	if(!vector_t->m_items)
	{
		free(vector_t);
		return NULL;
	}
	vector_t->m_originalSize=_initialSize;
	vector_t->m_allocatedSize=_initialSize;
	vector_t->m_nItems=0;
	vector_t->m_blockSize=_extensionBblockSize;
	return vector_t;
}
/*********************/
/*VectorDestroy*/
/*********************/

void VectorDestroy(Vector* _vector)
{
	if(_vector)
	{
		if(_vector->m_items)
		{
			free(_vector->m_items);
		}
		free(_vector->m_items);
	}
}

/*********************/
/*VectorAdd*/
/*********************/
ADTErr  VectorAdd(Vector *_vector,  int  _item)
{
	int* arr_tmp;
	if(!_vector)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_vector->m_allocatedSize==_vector->m_nItems)
	{
		arr_tmp=realloc(_vector->m_items, sizeof(int)*(_vector->m_allocatedSize+_vector->m_blockSize));
		if(!arr_tmp)
		{
			return ERR_REALLOCATION_FAILED;
		}
		_vector->m_items=arr_tmp;
		(_vector->m_allocatedSize) += _vector->m_blockSize;
	}
	_vector->m_items[_vector->m_nItems]=_item;
	(_vector->m_nItems) ++;
	return ERR_OK;
}

/*********************/
/*VectorDelete*/
/*********************/
ADTErr  VectorDelete(Vector *_vector,  int* _item)
{
	int* arr_tmp;
	if(!_vector || !_item)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(!_vector->m_nItems)
	{
		return ERR_UNDERFLOW;
	}
	(_vector->m_nItems) --;
	
	/*if the difirence betwin the number of items and the actual size is bigger then twise the size of the block size and the actual size is bigger
	  then the original size, short the arrey by one block size*/
	if(_vector->m_allocatedSize - _vector->m_nItems >= 2*_vector->m_blockSize &&
	                        _vector->m_allocatedSize > _vector->m_originalSize)
	{
		arr_tmp=realloc(_vector->m_items, sizeof(int)*(_vector->m_allocatedSize+_vector->m_blockSize));
		if(!arr_tmp)
		{
			return ERR_REALLOCATION_FAILED;
		}
		_vector->m_items=arr_tmp;
		(_vector->m_allocatedSize) -= _vector->m_blockSize;
	}
	return ERR_OK;
}

/*********************/
/*VectorGet*/
/*********************/
ADTErr  VectorGet(const Vector *_vector, size_t _index, int *_item)
{
	
	if(!_vector || !_item)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_index>=_vector->m_nItems)
	{
		return ERR_OVERFLOW;
	}
	*_item=_vector->m_items[_index];
	return ERR_OK;
}

/*********************/
/*VectorSet*/
/*********************/
ADTErr  VectorSet(Vector *_vector, size_t _index, int  _item)
{
	if(!_vector)
	{
		return ERR_NOT_INITIALIZED;
	}
	if(_index>=_vector->m_nItems)
	{
		return ERR_OVERFLOW;
	}
	_vector->m_items[_index]=_item;
	return ERR_OK;
}

/*********************/
/*VectorItemsNum*/
/*********************/
ADTErr  VectorItemsNum(const Vector *_vector, size_t* _numOfItems)
{
	if(!_vector || !_numOfItems)
	{
		return ERR_NOT_INITIALIZED;
	}
	*_numOfItems=_vector->m_nItems;
	return ERR_OK;
}

/*********************/
/*VectorPrint*/
/*********************/
void    VectorPrint(const Vector *_vector)
{
	int i;
	if(!_vector)
	{
		printf("ERR NOT INITIALIZED.\n");
		return;
	}
	for(i=0 ; i<_vector->m_nItems ; i++)
	{
		printf("Item number %d is %d.\n", i+1, _vector->m_items[i]);
	}
}

/*********************/
/*SmallPrint*/
/*********************/
void    SmallPrint(const Vector *_vector)
{
	int i;
	if(!_vector)
	{
		printf("ERR NOT INITIALIZED.\n");
		return;
	}
	printf("The number of items is %lu, the original size is %lu, the curent size is %lu, the block size is %lu.\n", _vector->m_nItems, _vector->m_originalSize, _vector->m_allocatedSize, _vector->m_blockSize);
}



