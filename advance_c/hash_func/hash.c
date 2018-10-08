
# include <stdio.h>
# include <stdlib.h>

# include "HashMap.h"
#include "list.h"
#include "list_itr.h"

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf

#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)

typedef void (*keyDestroy)(void* key);
typedef void (*valDestroy)(void* value);

typedef struct  
{
    void* m_key;
    void* m_item;
}Pair;

typedef struct  
{
    keyDestroy m_keyDestroy;
    valDestroy m_valDestroy;
}KeyValDestroy;

struct HashMap
{
    size_t          m_magic;    
    List**         	m_buckets;      /**< Array of buckets list*/
    size_t          m_size;         /**< Array size*/
    size_t          m_nOfBuckets;   /**< Num of non empty baskets*/
    size_t          m_nOfItems;     /**< Num of items in the set*/  
	HashFunction    m_hashFunc;     /**< The hash fanction*/
    EqualityFunction m_keysEqualFunc;/**< The key compare fanction*/
};


KeyValDestroy destroyFuncs_s;


/*********************
Pair_Key_Val_Destroy
**********************/
void Pair_Key_Val_Destroy(void* _pair)
{
	if(destroyFuncs_s->m_keyDestroy)
	{
		destroyFuncs_s->m_keyDestroy(_pair->m_key);
	}
	
	if(destroyFuncs_s->m_valDestroy)
	{
		destroyFuncs_s->m_valDestroy(_pair->m_item);
	}
	
	free(_pair);
}
/*********************
Pair_Destroy
**********************/
void Pair_Destroy(void* _pair)
{
	Pair_Key_Val_Destroy(_pair);
}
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
	for(_capacity = (*_capacity % 2 || *_capacity == 2) ? *_capacity : *_capacity + 1 ; 
		!IsPrime(*_capacity); 
		*_capacity += 2)
	{}
}

/*********************
BusketInit
**********************/
void BusketInit(HashMap _hash, size_t _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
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
    
    hash->m_buckets = (List**)malloc(_capacity * sizeof(List*));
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
size_t KeyIndex(HashMap* _hash, Pair* _pair)
{
	return (_hash->m_hashFunc(_pair->m_key)) % _hash->m_size;
}
/*********************
PairFind
**********************/
int PairFind(List* _list, EqualityFunction _keysEqualFunc, Pair* _pair)
{
	size_t i;
	ListItr itr;
	Pair* item;
	
	itr = ListItr_Begin( _list);
	
	for(i = List_size(_list) ; i > 0 ; --i)
	{
		item = ListItr_Get(itr);
		
		if(_keysEqualFunc(item->m_item, _pair->m_item))
		{
			return 1;
		}
		
		itr = ListItr_Next(itr);
	}
	
	return 0;
}

/*********************
PairInsert
**********************/
void PairInsert(HashMap* _hash, Pair* _pair)
{
	size_t key;
	
	key = KeyIndex(_hash, _pair);
	
	if(_hash->m_buckets[key] == NULL)
	{
		_hash->m_buckets[key] = List_Creat();
	}
	else if(PairFind(_hash->m_buckets[key],_hash->m_keysEqualFunc, _pair))
	{
		return MAP_KEY_DUPLICATE_ERROR;
	}
	
	if(!List_Size(_hash->m_buckets[key]))
	{
		++_hash->m_nOfBuckets;
	}
	
	List_PushHead(_hash->m_buckets[key], _pair);
	++_hash->m_nOfItems;
	
	return MAP_SUCCESS;
}

/*********************
MovePairs
**********************/
void MovePairs(HashMap* _map, HashMap* _newHash)
{
	size_t hashSize, listSize;
	Pair* pair;
	
	for(hashSize = 0 ; hashSize < _map->m_size ; ++hashSize)
	{
		if(_map->m_buckets[i])
		{
			for(listSize = List_size(_map->m_buckets[i]) ; listSize > 0 ; --listSize)
			{
				List_popHead(_map->m_buckets[i], &pair);
				PairInsert(_newHash, pair);
			}
			
			List_Destroy(_map->m_buckets[i], NULL);	
		}
	}
}
   
/*********************
PairCreate
**********************/
Pair* PairCreate(const void* _key, const void* _value)
{	
	Pair* pair;
	
	pair = (Pair*)malloc(sizeof(Pair));
	if(pair == NULL)
	{
		return NULL;
	}
	
	pair->m_key = _key;
	pair->m_item = _value;
	
	return pair;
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
void HashMap_Destroy(HashMap** _map, void (*_keyDestroy)(void* _key), void (*_valDestroy)(void* _value))
{
	int i;
	
	if(!IS_INVALID(*_map) || _map == NULL)
	{
		destroyFuncs_s->m_keyDestroy = _key;
		destroyFuncs_s->m_valDestroy = _value;
		
		for(i = 0 ; i < (*_map)->m_size ; ++i)
		{
			if((*_map)->m_buckets[i])
			{
				List_Destroy((*_map)->m_buckets[i], Pair_Destroy);
			}
		}
		
		(*_map)->m_magic = UNMAGIC;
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
	
	if(IS_INVALID(_map) || newCapacity == 0)
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	newHash = HashAllocation(newCapacity, _map->m_hashFunc, _map->m_keysEqualFunc);
	HashInit(_newHash, newCapacity, _map->m_hashFunc, _map->m_keysEqualFunc);
	
	if(newHash == NULL)
	{
		return MAP_ALLOCATION_ERROR;
	}
	
	MovePairs(_map, newHash);
	
	free(_map);
	
	_map = newHash;
	
	return MAP_SUCCESS;
}
/*********************
HashMap_Insert
**********************/
Map_Result HashMap_Insert(HashMap* _map, const void* _key, const void* _value)
{
	Pair* pair;
	
	if(IS_INVALID(_map))
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_key == NULL)
	{
		return MAP_KEY_NULL_ERROR
	}
	
	Pair = PairCreate(_key, _value);
	if(pair == NULL)
	{
		return MAP_ALLOCATION_ERROR;
	}
	
	return PairInsert(_map, pair);
}

/*********************
HashMap_Remove
**********************/
Map_Result HashMap_Remove(HashMap* _map, const void* _searchKey, void** _pValue)
{

}













