#include <stdio.h>
#include <stdlib.h>

#include "HashSet.h"

#define MAGIC 0x76256ad76ec

#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)
#define HASH_TEST(KEY, CARDINALITY) KEY % CARDINALITY

typedef size_t (*HashFunction)(size_t);

struct HashSet
{
    size_t  	m_magic;
/*        Array of items    */
    int*    	m_items;
/*        Array size    */
    size_t  	m_size;
/*        max capacity    */
    size_t  	m_capacity;
/*        Num of items exists in set    */
    size_t  	m_noItems;
/*        Lenght of longest colision chain in set    */
    size_t  	m_maxRehashedOps;
/*        How many time insert function was called    */
    size_t  	m_insertCount;
/*        How many time rehash function was called    */
    size_t  	m_totalRehash;
/*        the hash fanction    */
	HashFunction 	m_hashFunc;

};

/** @brief check if the number is prime.
 * @param _num: positive number.
 * @return one if prime, else zero.
 */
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

/*****************
HashSetCreate
*****************/
HashSet* HashSetCreate(size_t _capacity, float _loadFactor, size_t (*_hashFunction)(size_t))
{
	HashSet* set;
	int cardinality;
	if(0 == _capacity || 0 == _loadFactor || NULL == _hashFunction)
	{
		return NULL;
	}
	/*set the cardinality as the closest prime number higher then the capacity devided by the lode factor*/
	cardinality = _capacity / _loadFactor;
	/*check if the number is prime*/
	cardinality = ((cardinality % 2) || (2 == cardinality)) ? cardinality : cardinality + 1;
	while(IsPrime(cardinality) == 0)
	{
		cardinality += 2;
	}
	/*allocate the hash and the arrey(hash->m_items)*/
	set = (HashSet*) malloc(sizeof(HashSet));
	if(NULL == set)
	{
		return NULL;
	}
	
	set->m_items = (int*)calloc(cardinality, sizeof(int));
	if(NULL == set->m_items)
	{
		free(set);
		return NULL;
	}
	/*initialize the hash struct*/
	set->m_size = cardinality;
	set->m_capacity = _capacity;
	set->m_noItems = 0;
	set->m_maxRehashedOps = 0;
	set->m_insertCount = 0; 
	set->m_totalRehash = 0;
	set->m_hashFunc = *_hashFunction;
	set->m_magic = MAGIC;
	
	return set;
}

/*****************
HashSetDestroy
*****************/
void HashSetDestroy(HashSet* _set)
{
	if(!IS_INVALID(_set))
	{
		_set->m_magic = -1;
		free(_set->m_items);
		free(_set);
		_set = NULL;
	}
}

/*****************
HashSetInsert
*****************/
ADTErr HashSetInsert(HashSet* _set, size_t _data)
{
	size_t key, reHashCount = 0;
	if(IS_INVALID(_set) || _data == 0)
	{
		return ERR_NOT_INITIALIZED;
	}
	/*check if the array is full*/
	if(_set->m_noItems == _set->m_capacity)
	{
		return ERR_OVERFLOW;
	}
	key = _set->m_hashFunc(_data);/*TODO not use the word key, write this two lines in one line*/
	key = HASH_TEST(key, _set->m_size);
	
	
/*TODO change the while

for(index = HASH(_set, _data ; 
	NOT_FREE(_set, index) ;
	index = REHASH(_set, index))

*/


	while(1)
	{
		if(_set->m_items[key] <= 0)
		{
			_set->m_items[key] = _data;
			++_set->m_noItems;
			++_set->m_insertCount;
			break;
		}
		if(_set->m_items[key] == _data)
		{
			return ERR_ALREADY_EXISTS;
		}
		++reHashCount;
		key = _set->m_hashFunc(key + _data);
		key = HASH_TEST(key, _set->m_size);
	}
	
	_set->m_totalRehash = _set->m_totalRehash + reHashCount;
	
	if(_set->m_maxRehashedOps < reHashCount)
	{
		_set->m_maxRehashedOps = reHashCount;
	}
	return ERR_OK;
}
/*****************
HashSetRemove
*****************/
ADTErr HashSetRemove(HashSet* _set, size_t _data)
{
	size_t key, reHashCount = 0;

	if(IS_INVALID(_set) || _data == 0)
	{
		return ERR_NOT_INITIALIZED;
	}
	/*check if the arrey is full*/
	key = _set->m_hashFunc(_data);
	key = HASH_TEST(key, _set->m_size);
	
	while(reHashCount <= _set->m_maxRehashedOps)
	{
		if(_set->m_items[key] == _data)
		{
			_set->m_items[key] *= -1; 
			--_set->m_noItems;
			return ERR_OK;
		}
		++reHashCount;
		key = _set->m_hashFunc(key + _data);
		key = HASH_TEST(key, _set->m_size);
	}
	
	return ERR_NOT_FOUND;
}
/*****************
HashSetContains
*****************/
int HashSetContains(const HashSet* _set, size_t _data)
{
	size_t key, reHashCount = 0;
	if(IS_INVALID(_set) || _data == 0)
	{
		return 0;
	}
	/*check if the arrey is full*/
	key = _set->m_hashFunc(_data);
	key = HASH_TEST(key, _set->m_size);
	while(reHashCount <= _set->m_maxRehashedOps)
	{
		if(_set->m_items[key] == _data)
		{ 
			return 1;
		}
		++reHashCount;
		key = _set->m_hashFunc(key + _data);
		key = HASH_TEST(key, _set->m_size);
	}
	return 0;
}
/*****************
HashSetSize
*****************/
size_t HashSetSize(const HashSet* _set)
{
	return (IS_INVALID(_set)) ? 0 : _set->m_noItems;
}
/*****************
HashSetStatistics
*****************/
ADTErr HashSetStatistics(const HashSet* _set, size_t *_maxCollisionsEver, float *_averageCollisions)
{
	if(IS_INVALID(_set) || NULL == _maxCollisionsEver || NULL == _averageCollisions)
	{
		return ERR_NOT_INITIALIZED;
	}
	*_maxCollisionsEver = _set->m_maxRehashedOps;
	*_averageCollisions = _set->m_totalRehash / _set->m_insertCount;
	return ERR_OK;
}
/*****************
HashSetForEach
*****************/
void HashSetForEach(const HashSet* _set, void (*_userFunction)(size_t _data))
{
	int i;
	for(i = 0 ; i < _set->m_size ; ++i)
	{
		if (_set->m_items[i] > 0)
		{
			_userFunction(_set->m_items[i]);
		}
	}
		printf("\n");
}







