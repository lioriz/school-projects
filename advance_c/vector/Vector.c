#include <stdio.h>
#include <stdlib.h>

#include "vector.h"

#define MAGIC 0x0123bec456fec
#define IS_INVALID(V) ((V) == NULL || (V)->m_magic != MAGIC)
#define DESTROY 0

struct Vector
{
    void**  m_items;          /**< The items */	
    size_t  m_originalSize;   /**< original allocated space for items */
    size_t  m_allocatedSize;  /**< actual allocated space for items	*/
    size_t  m_nItems; 	      /**< actual number of items */
    size_t  m_blockSize;	  /**< the chunk size to be allocated when no space*/
    size_t  m_magic;
};

/*****************
AllItems
*****************/
size_t AllItems(const Vector* _vector, VectorElementAction _action, void (*_elementDestroy)(void* _item), void* _context)
{
	size_t i;
	
	if(_action != NULL && _elementDestroy == NULL)
	{
		for(i = 1 ; i <= _vector->m_nItems ; ++i)
		{
			if(_action(_vector->m_items[i], i, _context) == 0)
			{
				break;
			}	
		}	
	}
	else if(_action == NULL && _elementDestroy != NULL)
	{
		for(i = 1 ; i <= _vector->m_nItems ; ++i)
		{
			_elementDestroy((_vector)->m_items[i]);	
		}	
	}
	return i;
}
/*****************
CheckCapacity
*****************/
Vector_Result CheckCapacity(Vector* _vector)
{
	void** arr_tmp;
	
	if(_vector->m_allocatedSize == _vector->m_nItems)
	{
		if(_vector->m_blockSize == 0)
		{
			return VECTOR_OVERFLOW_EROR;
		}
		arr_tmp = realloc(_vector->m_items, sizeof(void*) * (VECTOR_SRART + _vector->m_allocatedSize + _vector->m_blockSize));
		
		if(arr_tmp == NULL)
		{
			return VECTOR_ALLOCATION_ERROR;
		}
		
		_vector->m_items = arr_tmp;
		(_vector->m_allocatedSize) += _vector->m_blockSize;
	}
	return VECTOR_SUCCESS;
}
/*****************
DecreaseAllocation
*****************/
void DecreaseAllocation(Vector* _vector)
{	
	void** arr_tmp;	
	
	if(_vector->m_allocatedSize - _vector->m_nItems >= 2 * _vector->m_blockSize &&
	                        _vector->m_allocatedSize > _vector->m_originalSize)
	{
		arr_tmp=realloc(_vector->m_items, sizeof(void*) * (_vector->m_allocatedSize - _vector->m_blockSize));
		
		if(arr_tmp != NULL)
		{
			_vector->m_items=arr_tmp;
			(_vector->m_allocatedSize) -= _vector->m_blockSize;
		}
	}
}

/**********************************/
/*****************
Vector_Create
*****************/
/*
	The function create the vector and initialize the parameters.
*/
Vector* Vector_Create(size_t _initialCapacity, size_t _blockSize)
{
	Vector* vector;
	
	if(_initialCapacity == 0 && _blockSize == 0)
	{
		return NULL;
	}
	
	vector = malloc(sizeof(Vector));
	
	if(vector == NULL)
	{
		return NULL;
	}
	vector->m_items = malloc((VECTOR_SRART + _initialCapacity) * sizeof(void*));
	if(vector->m_items == NULL)
	{
		free(vector);
		return NULL;
	}
	
	vector->m_originalSize = _initialCapacity;
	vector->m_allocatedSize = _initialCapacity;
	vector->m_nItems = 0;
	vector->m_blockSize = _blockSize;
	vector->m_magic = MAGIC;
	
	return vector;
}
/*****************
Vector_Destroy
*****************/
/*
	The function free the allocated memory and reset the address in the pointer.
*/
void Vector_Destroy(Vector** _vector, void (*_elementDestroy)(void* _item))
{
	if( ! IS_INVALID(*_vector))
	{
		AllItems(*_vector, NULL, _elementDestroy, NULL);
		
		(*_vector)->m_magic = DESTROY;
		free((*_vector)->m_items);
		free(*_vector);
		*_vector = NULL;
	}
}
/*****************
Vector_Append
*****************/
/*
	The function add new item to the vector, if the vector reached the capacity the function reallocate by block size.
*/
Vector_Result Vector_Append(Vector* _vector, void* _item)
{
	Vector_Result status;
	
	if(IS_INVALID(_vector))
	{
		return VECTOR_UNINITIALIZED_ERROR;
	}

	status = CheckCapacity(_vector);
	
	if(status != VECTOR_SUCCESS)
	{
		return status;
	}
	
	++ (_vector->m_nItems);
	_vector->m_items[_vector->m_nItems] = _item;
	
	return VECTOR_SUCCESS;
}

/*****************
Vector_Remove
*****************/
/*
	The function delete item from the vector and reallocate the vector size if needed.
*/
Vector_Result Vector_Remove(Vector* _vector, void** _pValue)
{
	if(IS_INVALID(_vector) || _pValue == NULL)
	{
		return VECTOR_UNINITIALIZED_ERROR;
	}
	
	if(_vector->m_nItems == 0)
	{
		return VECTOR_UNDERFLOW_ERROR;
	}
	
	*_pValue = _vector->m_items[_vector->m_nItems];
	--(_vector->m_nItems);
	
	DecreaseAllocation(_vector);
	
	return VECTOR_SUCCESS;
}



/*****************
Vector_Get
*****************/
/*
	The function get value of item at specific index from the the Vector.
*/
Vector_Result Vector_Get(const Vector* _vector, size_t _index, void** _pValue)
{
	
	if(IS_INVALID(_vector) || _pValue == NULL)
	{
		return VECTOR_UNINITIALIZED_ERROR;
	}
	
	if(_index  > _vector->m_nItems || _index < 1)
	{
		return VECTOR_INDEX_OUT_OF_BOUNDS_ERROR;
	}
	
	*_pValue = _vector->m_items[_index];
	
	return VECTOR_SUCCESS;
}
/*****************
Vector_Set
*****************/
/*
	The function set an item at specific index to a new value.
*/
Vector_Result Vector_Set(Vector* _vector, size_t _index, void*  _value)
{
	if(IS_INVALID(_vector) || _index < 1 || _value == NULL)
	{
		return VECTOR_UNINITIALIZED_ERROR;
	}
	
	if(_index > _vector->m_nItems)
	{
		return VECTOR_INDEX_OUT_OF_BOUNDS_ERROR;
	}
	
	_vector->m_items[_index] = _value;
	
	return VECTOR_SUCCESS;
}
/*****************
Vector_Size
*****************/
/*
	The function get the number of actual items currently in the vector.
*/
size_t Vector_Size(const Vector* _vector)
{
	if(IS_INVALID(_vector))
	{
		return 0;
	}
	
	return _vector->m_nItems;
}
/*****************
Vector_Capacity
*****************/
/*
	The function get the current capacity of the vector.
*/
size_t Vector_Capacity(const Vector* _vector)
{
	if(IS_INVALID(_vector))
	{
		return 0;
	}
	
	return _vector->m_allocatedSize;
}
/*****************
Vector_ForEach
*****************/
size_t Vector_ForEach(const Vector* _vector, VectorElementAction _action, void* _context)
{
	if(IS_INVALID(_vector))
	{
		return 0;
	}
	
	return AllItems(_vector, _action, NULL, _context);
}







