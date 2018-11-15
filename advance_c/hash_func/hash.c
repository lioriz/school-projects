
# include <stdio.h>
# include <stdlib.h>

# include "HashMap.h"
#include "bucket.h"

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf

#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)


struct HashMap
{
    size_t          m_magic;    
    Bucket**        m_buckets;      /**< Array of buckets*/
    size_t          m_size;         /**< Array size*/
    size_t          m_nOfBuckets;   /**< Num of non empty baskets*/
    size_t          m_nOfItems;     /**< Num of items in the set*/  
	HashFunction    m_hashFunc;     /**< The hash fanction*/
    EqualityFunction m_keysEqualFunc;/**< The key compare fanction*/
};

/*********************
IsPrime
**********************/
int IsPrime(int _num)
{
	int i;
	/*for 0, 1 return o*/
	if (_num <= 1) return 0;
	/*for 2, 3 return 1*/
   	if (_num <= 3) return 1;
	/*check if the number is deviding with the odd numbers smaller then his half size*/
	for(i = _num / 2 ; i > 1 ; i -= 2)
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
    
    _hash->m_size = _capacity;
    _hash->m_nOfBuckets = 0;
    _hash->m_nOfItems = 0;
    _hash->m_hashFunc = _hashFunc;
    _hash->m_keysEqualFunc = _keysEqualFunc;
    _hash->m_magic = MAGIC;
}
/*********************
HashAllocation
**********************/
HashMap* HashAllocation(size_t _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
{
    HashMap* hash;

	if(_capacity == 0 || _hashFunc == NULL || _keysEqualFunc == NULL)
    {
        return NULL;
    }
	
	PrimeCapacity(&_capacity);	
	
    hash = (HashMap*)malloc(sizeof(HashMap));
    if(hash == NULL)
    {
    	return NULL;
    }
    
    hash->m_buckets = (Bucket**)malloc(_capacity * sizeof(Bucket*));
    if(hash->m_buckets == NULL)
    {
    	free(hash);
    	return NULL;
    }
    
    return hash;
}
   
/*********************
KeyIndex
**********************/
size_t KeyIndex(HashMap* _map, void* _key)
{
	return _map->m_hashFunc(_key) % _map->m_size;
}

/*********************
MovePairs
**********************/
Map_Result MovePairs(HashMap* _map, HashMap* _newHash)
{
	size_t hashIndex = 0, bucketSize = 0;
	Pair* pair;
	
	for(hashIndex = 0 ; hashIndex < _map->m_size ; ++hashIndex)
	{
		if(_map->m_buckets[hashIndex])
		{
			for(bucketSize = Bucket_Size(_map->m_buckets[hashIndex]) ; bucketSize > 0 ; --bucketSize)
			{
				if(Bucket_Pop(_map->m_buckets[hashIndex], (void**)&pair) != BUCKET_SUCCESS || PairInsert(_newHash, pair)!= MAP_SUCCESS)
				{
					return MAP_ALLOCATION_ERROR;
				}
			}
			
			Bucket_Destroy(&(_map->m_buckets[hashIndex]), NULL);	
		}
	}

	free(_map->m_buckets);

	return MAP_SUCCESS;
}
   

/*********************
keyFind
**********************/
Map_Result keyFind(size_t* index, BucketItr* itr, HashMap* _map, const void* _searchKey)
{
	*index = KeyIndex(_map, (void*)_searchKey);

	if(_map->m_buckets[*index] == NULL)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}
	
	*itr = PairItrFind(_map->m_buckets[*index], _map->m_keysEqualFunc, (void*)_searchKey);

	if(!*itr)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}

	return MAP_SUCCESS;
}

/****************************************************************************************/
/*********************
HashMap_Create
**********************/
HashMap* HashMap_Create(size_t _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
{
    HashMap* hash;
	
	hash = HashAllocation(_capacity, _hashFunc, _keysEqualFunc);
	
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

		for(i = 0 ; i < (*_map)->m_size ; ++i)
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
HashMap_Rehash
**********************/
Map_Result HashMap_Rehash(HashMap *_map, size_t newCapacity)
{
	HashMap* newHash;
	Map_Result status;

	if(IS_INVALID(_map) || newCapacity == 0)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	newHash = HashAllocation(newCapacity, _map->m_hashFunc, _map->m_keysEqualFunc);
	HashInit(newHash, newCapacity, _map->m_hashFunc, _map->m_keysEqualFunc);
	
	if(newHash == NULL)
	{
		return MAP_ALLOCATION_ERROR;
	}
	
	status = MovePairs(_map, newHash);
	
	if(status == MAP_SUCCESS)
	{
		*_map = *newHash;
		free(newHash);
	}

	return status;
}

/*********************
HashMap_Insert
**********************/
Map_Result HashMap_Insert(HashMap* _map, const void* _key, const void* _value)
{
	Pair* pair;
	Map_Result status;
	int index;

	if(IS_INVALID(_map))
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_key == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}

	index = KeyIndex(_map, _key);
/**/
	status = KeyValInsert(&(_map->m_buckets[index]), &(_map->m_nOfBuckets), &(_map->m_nOfItems), _map->m_keysEqualFunc, _key, _value);
/**/
	return status;
}

/*********************
HashMap_Remove
**********************/
Map_Result HashMap_Remove(HashMap* _map, const void* _searchKey, void** _pValue)
{
	BucketItr itr = NULL;
	size_t index = 0;
	Map_Result status = 0;

	if(IS_INVALID(_map) || _pValue == NULL)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_searchKey == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}
	
	index = KeyIndex(_map, _searchKey);
/**/
	RemovePair(_map->m_buckets[index], _map->numberOfBuckets, _map->m_nOfItems, _map->m_keysEqualFunc, _searchKey, _pValue);
/**/
	return status;
}

/*********************
HashMap_Find
**********************/
Map_Result HashMap_Find(const HashMap* _map, const void* _key, void** _pValue)
{
	BucketItr itr;
	Pair* pair;
	size_t index;
	Map_Result status;

	if(IS_INVALID(_map) || _pValue == NULL)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_key == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}
Bucket_Result BucketFind()
	status = keyFind(&index, &itr, (HashMap*)_map, _key);

	if(status == MAP_SUCCESS)
	{
		pair = BucketItr_Get(itr);
		*_pValue = pair->m_item;
	}
	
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
	BucketItr begin, end;
	Pair* pair;

	if(IS_INVALID(_map) || _action == NULL)
	{
		return count;
	}
	
	for(hashIndex = 0 ; hashIndex < _map->m_size ; ++hashIndex)
	{
		if(_map->m_buckets[hashIndex])
		{
			begin = BucketItr_Begin((_map)->m_buckets[hashIndex]);
			end = BucketItr_End((_map)->m_buckets[hashIndex]);

			for(; !BucketItr_Equals(begin , end) ; begin = BucketItr_Next(begin))
			{
				++count;
				pair = (Pair*)BucketItr_Get(begin);
				if(!_action((const void*)(pair->m_key), pair->m_item, _context))
				{
					return count;
				}
			}
		}
	}
	
	return count;
}




