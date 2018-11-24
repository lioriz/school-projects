
#include <stdio.h>
#include <stdlib.h>

#include "HashMap.h"
#include "bucket.h"
#include "mutex.h"


#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf

#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)


struct HashMap
{
    size_t          m_magic;    
    Bucket**        m_buckets;      /**< Array of buckets*/
    Mutex*			m_mutex;		/**< Mutex for the buckets*/	
	size_t          m_capacity;     /**< Array size*/
    size_t          m_nOfBuckets;   /**< Num of non empty baskets*/
    size_t          m_nOfItems;     /**< Num of items in the set*/  
	HashFunction    m_hashFunc;     /**< The hash function*/
    EqualityFunction m_keysEqualFunc;/**< The key compare function*/
};

/*********************
IsPrime
**********************/
int IsPrime(int _num)
{
	int i = 0;
	/*for 0, 1 return o*/
	if (_num <= 1) return 0;
	/*for 2, 3 return 1*/
   	if (_num <= 3) return 1;
	/*check if the number is deviding with the odd numbers smaller then his half size*/
	i = ((_num / 2) % 2) ? _num / 2 : _num / 2 - 1;
	for( ; i > 1 ; i -= 2)
	{
		if((_num % i) == 0)
		{
			return 0;
		}
	}
	return 1;
}
/*********************
PrimeCapacity
**********************/
void PrimeCapacity(size_t* _capacity)
{
	*_capacity = (*_capacity % 2 || *_capacity == 2) ? *_capacity : *_capacity + 1;

	for( ; !IsPrime(*_capacity) ; *_capacity += 2)
	{}
}

/*********************
HashInit
**********************/
void HashInit(HashMap* _hash, size_t _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
{
	int i;
	
    for(i = 0 ; i < _capacity ; ++i)
    {
    	_hash->m_buckets[i] = NULL;
    }
    
    _hash->m_capacity = _capacity;
    _hash->m_nOfBuckets = 0;
    _hash->m_nOfItems = 0;
    _hash->m_hashFunc = _hashFunc;
    _hash->m_keysEqualFunc = _keysEqualFunc;
    _hash->m_magic = MAGIC;
}
/*********************
HashAllocation
**********************/
HashMap* HashAllocation(size_t* _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
{
    HashMap* hash;

	if(*_capacity == 0 || _hashFunc == NULL || _keysEqualFunc == NULL)
    {
        return NULL;
    }
	
	PrimeCapacity(_capacity);	
	
    hash = (HashMap*)malloc(sizeof(HashMap));
    if(hash == NULL)
    {
    	return NULL;
    }
    
    hash->m_buckets = (Bucket**)malloc(*_capacity * sizeof(Bucket*));
    if(hash->m_buckets == NULL)
    {
    	free(hash);
    	return NULL;
    }

	hash->m_mutex = Mutex_Create(*_capacity);
    if(hash->m_mutex == NULL)
    {
    	free(hash->m_buckets);
		free(hash);
    	return NULL;
    }

    return hash;
}
   
/*********************
KeyIndex
**********************/
size_t KeyIndex(const HashMap* _map, const void* _key)
{
	return _map->m_hashFunc(_key) % _map->m_capacity;
}

/****************************************************************************************/

/*********************
HashMap_Create
**********************/
HashMap* HashMap_Create(size_t _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
{
    HashMap* hash;
	
	hash = HashAllocation(&_capacity, _hashFunc, _keysEqualFunc);
	
	if(hash == NULL)
	{
		return hash;
	}
	
    HashInit(hash, _capacity, _hashFunc, _keysEqualFunc);
    
    return hash;
}

/*********************
HashMap_Destroy
**********************/
void HashMap_Destroy(HashMap** _map, keyDestroy _key, valDestroy _value)
{
	int i;
	
	if(!IS_INVALID(*_map) || _map == NULL)
	{
		(*_map)->m_magic = UNMAGIC;

		for(i = 0 ; i < (*_map)->m_capacity ; ++i)
		{
			if((*_map)->m_buckets[i])
			{
				Bucket_Destroy(&((*_map)->m_buckets[i]), _key, _value);
			}
		}
		
		free((*_map)->m_buckets);
		free(*_map);
		*_map = NULL;
	}
}
/*********************
HashMap_Insert
**********************/
Map_Result HashMap_Insert(HashMap* _map, const void* _key, const void* _value)
{
	Map_Result status;
	int index = 0, mutexStatus = 0;

	if(IS_INVALID(_map))
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_key == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}

	index = KeyIndex(_map, _key);
	
	mutexStatus = Mutex_Lock(_map->m_mutex, index);
	if(mutexStatus != 0)
	{
		return MAP_MUTEX_ERROR;
	}

	status = Bucket_Insert(&(_map->m_buckets[index]), &(_map->m_nOfBuckets), &(_map->m_nOfItems), _map->m_keysEqualFunc, _key, _value);

	Mutex_Unlock(_map->m_mutex, index);

	return status;
}

/*********************
HashMap_UpSert
**********************/
Map_Result HashMap_UpSert(HashMap* _map, const void* _key, const void* _value, void* (*_UpDateFunc)(void* _OldValue, void* _NewValue))
{
	Map_Result status;
	int index, mutexStatus;

	if(IS_INVALID(_map) || NULL == _UpDateFunc)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_key == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}

	index = KeyIndex(_map, _key);

	mutexStatus = Mutex_Lock(_map->m_mutex, index);
	if(mutexStatus != 0)
	{
		return MAP_MUTEX_ERROR;
	}

	status = Bucket_Insert(&(_map->m_buckets[index]), &(_map->m_nOfBuckets), &(_map->m_nOfItems), _map->m_keysEqualFunc, _key, _value);
	
	if(status == MAP_KEY_DUPLICATE_ERROR)
	{
		status = Bucket_Update(_map->m_buckets[index], _key, _value, _map->m_keysEqualFunc, _UpDateFunc);
	}

	Mutex_Unlock(_map->m_mutex, index);

	return status;
}

/*********************
HashMap_Remove
**********************/
Map_Result HashMap_Remove(HashMap* _map, const void* _searchKey, void** _pValue)
{
	size_t index = 0;
	Map_Result status = 0;
	int mutexStatus;

	if(IS_INVALID(_map) || _pValue == NULL)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_searchKey == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}
	
	index = KeyIndex(_map, _searchKey);

	mutexStatus = Mutex_Lock(_map->m_mutex, index);
	if(mutexStatus != 0)
	{
		return MAP_MUTEX_ERROR;
	}

	status = Bucket_Remove(_map->m_buckets[index], &(_map->m_nOfBuckets), &(_map->m_nOfItems), _map->m_keysEqualFunc, _searchKey, _pValue);

	Mutex_Unlock(_map->m_mutex, index);

	return status;
}

/*********************
HashMap_Find
**********************/
Map_Result HashMap_Find(const HashMap* _map, const void* _key, void** _pValue)
{
	size_t index;
	Map_Result status;
	int mutexStatus;

	if(IS_INVALID(_map) || _pValue == NULL)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_key == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}

	index = KeyIndex(_map, _key);

	mutexStatus = Mutex_Lock(_map->m_mutex, index);
	if(mutexStatus != 0)
	{
		return MAP_MUTEX_ERROR;
	}

	status = Bucket_Find(_map->m_buckets[index], _pValue, _map->m_keysEqualFunc, _key);

	Mutex_Unlock(_map->m_mutex, index);

	return status;
}

/*********************
HashMap_Size
**********************/
size_t HashMap_Size(const HashMap* _map)
{
	if(IS_INVALID(_map))
	{
		return 0;
	}

	return _map->m_nOfItems;
}

/*********************
HashMap_ForEach
**********************/
size_t HashMap_ForEach(const HashMap* _map, KeyValueActionFunction _action, void* _context)
{
	size_t hashIndex, count = 0; 
	int mutexStatus;

	if(IS_INVALID(_map) || _action == NULL)
	{
		return count;
	}
	
	for(hashIndex = 0 ; hashIndex < _map->m_capacity ; ++hashIndex)
	{
		
		mutexStatus = Mutex_Lock(_map->m_mutex, hashIndex);
		if(mutexStatus != 0)
		{
			return MAP_MUTEX_ERROR;
		}

		if(_map->m_buckets[hashIndex])
		{	
			count += Bucket_forEach(_map->m_buckets[hashIndex], _action, _context);
		}

		Mutex_Unlock(_map->m_mutex, hashIndex);
	}
	
	return count;
}


/*********************
HashMap_RemoveForEach
**********************/
size_t HashMap_RemoveForEach(HashMap* _map, KeyValueActionFunction _action, void (*_keyDestroy)(void* _key), void (*_valDestroy)(void* _value), void* _context)
{
	size_t hashIndex, count = 0; 
	int mutexStatus;

	if(IS_INVALID(_map) || _action == NULL)
	{
		return count;
	}
	
	for(hashIndex = 0 ; hashIndex < _map->m_capacity ; ++hashIndex)
	{
		
		mutexStatus = Mutex_Lock(_map->m_mutex, hashIndex);
		if(mutexStatus != 0)
		{
			return MAP_MUTEX_ERROR;
		}

		if(_map->m_buckets[hashIndex])
		{	
			count += Bucket_forEach(_map->m_buckets[hashIndex], _action, _context);
			Bucket_Destroy(&(_map->m_buckets[hashIndex]), _keyDestroy, _valDestroy);
		}

		Mutex_Unlock(_map->m_mutex, hashIndex);
	}

	_map->m_nOfBuckets = 0;
	_map->m_nOfItems = 0;

	return count;
}


