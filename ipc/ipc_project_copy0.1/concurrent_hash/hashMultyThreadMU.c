#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif /*_XOPEN_SOURCE*/

#include <stdio.h>
#include <unistd.h>
#include<pthread.h>


#include "HashMap.h"
#include "mu_test.h"

# define NUM_OF_TEST 100
# define NUM_OF_THREAD 40

#define ASSERT_THAT_THREAD(e)      do{ if(!(e)) return NULL;} while(0)


pthread_mutex_t keyLock = PTHREAD_MUTEX_INITIALIZER;
int globalKey;
int globalValue;


void KeyValInit(int* key, int* value, size_t size)
{
	int i;

	for(i = 0 ; i < size ; ++i)
	{
		pthread_mutex_lock(&keyLock);
		
		key[i] = globalKey++;
		value[i] = globalValue++;
		
		pthread_mutex_unlock(&keyLock);
	}
}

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

void* UpDateFunc(void* _oldValue, void* _newValue)
{
	int *old = (int*)_oldValue, *new = (int*)_newValue; 

	*old += *new;

	return old; 
}

void* func(void* _map)
{
	HashMap* map = (HashMap*)_map;
	Map_Result status;
	int i, key[NUM_OF_TEST], value[NUM_OF_TEST], *ptrVal, upsert = 1;
	size_t returnVal = 0;

	KeyValInit(key, value, NUM_OF_TEST);
	
	usleep(500);

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Insert(map, &key[i], &value[i]);
		if(status != MAP_SUCCESS)
		{
			printf("insert #i %d\n", i);
			return NULL;
		}
		++returnVal;
	}

	usleep(500);

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Remove(map, &key[i], (void**)&ptrVal);
		if(status != MAP_SUCCESS)
		{
			printf("remove #i %d\n", i);
			return NULL;
		}
		if(*ptrVal != value[i])
		{
			printf("remove #i %d, key %d, value %d, ptrval %d\n", i, key[i], value[i], *ptrVal);
			return NULL;
		}
		++returnVal;
	}

	usleep(500);

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Insert(map, &key[i], &value[i]);
		++returnVal;
	}

	usleep(500);

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_UpSert(map, &key[i], &upsert, UpDateFunc);
		if(status != MAP_SUCCESS)
		{
			printf("upsert #i %d, upsert %d\n", i, upsert);
			return NULL;
		}
		++returnVal;
	}

	usleep(500);

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Remove(map, &key[i], (void**)&ptrVal);
		if(*ptrVal != value[i])
		{
			printf("remove after upsert #i %d, key %d, value %d, ptrval %d\n", i, key[i], value[i], *ptrVal);
			return NULL;
		}
		++returnVal;
	}

	return (void*)returnVal;
}

/*************************************************************************/

UNIT(multiple_remove_check_value)
	
	HashMap* map;
	int i;
	size_t value = 0;
	pthread_t thread[NUM_OF_THREAD];

	globalKey = 0;
	globalValue = 0;

	map = HashMap_Create(2, HashFunc1, EqualityFunc1);

	for(i = 0 ; i < NUM_OF_THREAD ; ++i)
	{
		pthread_create(&thread[i], NULL, func, map);
	}

	for(i = 0 ; i < NUM_OF_THREAD ; ++i)
	{
		pthread_join(thread[i], (void**)value);
		ASSERT_THAT(!value);
	}

	HashMap_Destroy(&map, NULL, NULL);

END_UNIT

UNIT(size_find_check)
	
	HashMap* map;
	Map_Result status;
	int i, key[NUM_OF_TEST], value[NUM_OF_TEST], *ptrVal;

	sleep(1);

	map = HashMap_Create(7, HashFunc1, EqualityFunc1);

	KeyValInit(key, value, NUM_OF_TEST);
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		HashMap_Insert(map, &key[i], &value[i]);
		ASSERT_THAT(HashMap_Size(map) == i + 1);
	}

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Find(map, &key[i], (void**)&ptrVal);
		ASSERT_THAT(status == MAP_SUCCESS);
		ASSERT_THAT(*ptrVal == value[i]);
	}

	for(i = 0 ; i < 7 ; ++i)
	{
		HashMap_Remove(map, &key[i], (void**)&ptrVal);
		ASSERT_THAT(HashMap_Size(map) == NUM_OF_TEST - i - 1);
	}

	for(i = 0 ; i < 7 ; ++i)
	{
		HashMap_Insert(map, &key[i], &value[i]);
		ASSERT_THAT(HashMap_Size(map) == NUM_OF_TEST - 7 + i + 1);
	}

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		status = HashMap_Find(map, &key[i], (void**)&ptrVal);
		ASSERT_THAT(status == MAP_SUCCESS);
		ASSERT_THAT(*ptrVal == value[i]);
	}


	HashMap_Destroy(&map, NULL, NULL);

END_UNIT


TEST_SUITE(framework test)

	TEST(multiple_remove_check_value)
	TEST(size_find_check)

END_SUITE

