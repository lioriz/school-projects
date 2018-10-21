#include <stdio.h>

#include "HashMap.h"
#include "mu_test.h"

# define NUM_OF_TEST 1000

size_t HashFunc1(const void* _key)
{
	return *(int*)_key * 17;
}


int EqualityFunc1(const void* _firstKey, const void* _secondKey)
{
	return (*(int*)_firstKey == *(int*)_secondKey);
}


int	KeyValueActionFunc1(const void* _key, void* _value, void* _context)
{
	return 0;
}

void KeyValInit(int* key, int* value, size_t size)
{
	int i;

	for(i = 0 ; i < size ; ++i)
	{
		key[i] = i;
		value[i] = i;
	}
}


/*************************************************************************/

UNIT(error_tests)
	
	HashMap* map;
	Map_Result status;
	int key, value, *ptrVal;

	map = HashMap_Create(0, HashFunc1, EqualityFunc1);
	ASSERT_THAT(map == NULL);
	
	map = HashMap_Create(4, NULL, EqualityFunc1);
	ASSERT_THAT(map == NULL);
	
	map = HashMap_Create(3, HashFunc1, NULL);
	ASSERT_THAT(map == NULL);
	

	map = HashMap_Create(7, HashFunc1, EqualityFunc1);



	status = HashMap_Rehash(NULL, 8);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

	status = HashMap_Rehash(map, 0);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

	status = HashMap_Insert(map, NULL, &value);
	ASSERT_THAT(status == MAP_KEY_NULL_ERROR);

	status = HashMap_Insert(NULL, &key, &value);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

	status = HashMap_Remove(map, NULL, (void**)&ptrVal);
	ASSERT_THAT(status == MAP_KEY_NULL_ERROR);

	status = HashMap_Remove(NULL, &key, (void**)&ptrVal);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

	status = HashMap_Remove(map, &key, (void**)&ptrVal);
	ASSERT_THAT(status == MAP_KEY_NOT_FOUND_ERROR);

	HashMap_Destroy(&map, NULL, NULL);


	status = HashMap_Remove(map, &key, (void**)&ptrVal);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

	status = HashMap_Insert(map, &key, &value);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

	status = HashMap_Rehash(map, 5);
	ASSERT_THAT(status == MAP_UNINITIALIZED_ERROR);

END_UNIT

UNIT(normal_tests)
	
	HashMap* map;
	Map_Result status;
	int key = 7, value = 8, *ptrVal;

	map = HashMap_Create(7, HashFunc1, EqualityFunc1);
	ASSERT_THAT(map != NULL);
	
	status = HashMap_Insert(map, &key, &value);
	ASSERT_THAT(status == MAP_SUCCESS);

	status = HashMap_Remove(map, &key, (void**)&ptrVal);
	ASSERT_THAT(status == MAP_SUCCESS);

	key = 9;

	status = HashMap_Remove(map, &key, (void**)&ptrVal);
	ASSERT_THAT(status == MAP_KEY_NOT_FOUND_ERROR);

	status = HashMap_Rehash(map, 8);
	ASSERT_THAT(status == MAP_SUCCESS);


	HashMap_Destroy(&map, NULL, NULL);

END_UNIT

UNIT(multiple_insert_rehash)
	
	HashMap* map;
	Map_Result status;
	int i, key[NUM_OF_TEST], value[NUM_OF_TEST];

	map = HashMap_Create(7, HashFunc1, EqualityFunc1);

	KeyValInit(key, value, NUM_OF_TEST);
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Insert(map, &key[i], &value[i]);
		ASSERT_THAT(status == MAP_SUCCESS);
	}

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Rehash(map, 8 + i);
		ASSERT_THAT(status == MAP_SUCCESS);
	}

	HashMap_Destroy(&map, NULL, NULL);

END_UNIT

UNIT(multiple_remove_check_value)
	
	HashMap* map;
	Map_Result status;
	int i, key[NUM_OF_TEST], value[NUM_OF_TEST], *ptrVal;

	map = HashMap_Create(7, HashFunc1, EqualityFunc1);

	KeyValInit(key, value, NUM_OF_TEST);
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Insert(map, &key[i], &value[i]);
	}

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Remove(map, &key[i], (void**)&ptrVal);
		ASSERT_THAT(*ptrVal == i);
	}

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Insert(map, &key[i], &value[i]);
	}
		
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Rehash(map, 8 + i);
		ASSERT_THAT(status == MAP_SUCCESS);
	}

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Remove(map, &key[i], (void**)&ptrVal);
		ASSERT_THAT(*ptrVal == i);
	}

	HashMap_Destroy(&map, NULL, NULL);

END_UNIT


/*

Map_Result HashMap_Remove(HashMap* _map, const void* _searchKey, void** _pValue);
{
	ListItr itr;
	size_t index;

	if(IS_INVALID(_map))
	{
		return MAP_UNINITIALIZED_ERROR;
	}
	
	if(_searchKey == NULL)
	{
		return MAP_KEY_NULL_ERROR;
	}

	index = KeyIndex(_map, (void*)_searchKey);

	if(_map->m_buckets[index] == NULL)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}
	
	itr = PairItrFind(_map->m_buckets[index], _map->m_keysEqualFunc, (void*)_searchKey);

	if(!itr)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}

	return RemovePair(_map, index, itr, _pValue);	
}


*/


TEST_SUITE(framework test)

	TEST(error_tests)
	TEST(normal_tests)
	TEST(multiple_insert_rehash)
	TEST(multiple_remove_check_value)

END_SUITE

