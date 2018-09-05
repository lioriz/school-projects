#include <stdio.h>
#include "HashSet.h"
#include "mu_test.h"

#define STEPS 128
/*********************
HashFunc
*********************/

size_t HashFunc(size_t _ver)
{
	return _ver * 2 + 1;
}
/*********************
print
*********************/
void HashPrint(size_t _element)
{
	printf("%lu ", _element);
}
/*********************
hash_create
*********************/

/**hash_create_normal**/
UNIT(hash_create_normal)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(set != NULL);
	HashSetDestroy(set);
END_UNIT
/**hash_create_capacity_zero**/
UNIT(hash_create_capacity_zero)
	HashSet* set;
	set = HashSetCreate(0, 0.3, HashFunc);
	ASSERT_THAT(set == NULL);
END_UNIT
/**hash_create_loadFactor_zero**/
UNIT(hash_create_loadFactor_zero)
	HashSet* set;
	set = HashSetCreate(4, 0, HashFunc);
	ASSERT_THAT(set == NULL);
END_UNIT
/*********************
hash_insert
*********************/
/**hash_insert_normal**/
UNIT(hash_insert_normal)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	HashSetDestroy(set);
END_UNIT
/**hash_insert_null_set**/
UNIT(hash_insert_null_set)
	ASSERT_THAT(HashSetInsert(NULL, 13) == ERR_NOT_INITIALIZED);
END_UNIT
/**hash_insert_data_zero**/
UNIT(hash_insert_data_zero)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 0) == ERR_NOT_INITIALIZED);
	HashSetDestroy(set);
END_UNIT
/**hash_insert_after_destroy**/
UNIT(hash_insert_after_destroy)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetInsert(set, 4) == ERR_NOT_INITIALIZED);
END_UNIT

/**hash_insert_overflow**/
UNIT(hash_insert_overflow)
	HashSet* set;
	set = HashSetCreate(2, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set, 17) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set, 12) == ERR_OVERFLOW);
	HashSetDestroy(set);
END_UNIT
/**hash_insert_exsist_data**/
UNIT(hash_insert_exsist_data)
	HashSet* set;
	set = HashSetCreate(2, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_ALREADY_EXISTS);
	HashSetDestroy(set);
END_UNIT
/*********************
hash_remove
*********************/
/**hash_remove_normal**/
UNIT(hash_remove_normal)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetRemove(set, 1) == ERR_NOT_FOUND);
	ASSERT_THAT(HashSetRemove(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetRemove(set, 13) == ERR_NOT_FOUND);
	HashSetDestroy(set);
END_UNIT
/**hash_remove_null_set**/
UNIT(hash_remove_null_set)
	ASSERT_THAT(HashSetRemove(NULL, 13) == ERR_NOT_INITIALIZED);
END_UNIT
/**hash_remove_data_zero**/
UNIT(hash_remove_data_zero)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetRemove(set, 0) == ERR_NOT_INITIALIZED);
	HashSetDestroy(set);
END_UNIT
/**hash_remove_after_destroy**/
UNIT(hash_remove_after_destroy)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetRemove(set, 4) == ERR_NOT_INITIALIZED);
END_UNIT
/*********************
hash_contains
*********************/
/**hash_contains_normal**/
UNIT(hash_contains_normal)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetContains(set, 13) == 1);
	ASSERT_THAT(HashSetContains(set, 3) == 0);
	HashSetDestroy(set);
END_UNIT
/**hash_contains_null_set**/
UNIT(hash_contains_null_set)
	ASSERT_THAT(HashSetContains(NULL, 13) == 0);
END_UNIT
/**hash_contains_data_zero**/
UNIT(hash_contains_data_zero)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetContains(set, 0) == 0);
	HashSetDestroy(set);
END_UNIT
/**hash_contains_after_destroy**/
UNIT(hash_contains_after_destroy)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetContains(set, 4) == 0);
END_UNIT
/**hash_contains_after_remove**/
UNIT(hash_contains_after_remove)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetContains(set, 13) == 1);
	ASSERT_THAT(HashSetRemove(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetContains(set, 13) == 0);
	HashSetDestroy(set);
END_UNIT
/*********************
hash_size
*********************/
/**hash_size_normal**/
UNIT(hash_size_normal)
	HashSet* set;
	set = HashSetCreate(16, 0.3, HashFunc);
	ASSERT_THAT(HashSetInsert(set, 13) == ERR_OK);
	ASSERT_THAT(HashSetSize(set) == 1);
	ASSERT_THAT(HashSetInsert(set, 3) == ERR_OK);
	ASSERT_THAT(HashSetSize(set) == 2);
	ASSERT_THAT(HashSetRemove(set, 3) == ERR_OK);
	ASSERT_THAT(HashSetSize(set) == 1);
	HashSetDestroy(set);
END_UNIT
/**hash_size_null_set**/
UNIT(hash_size_null_set)
	ASSERT_THAT(HashSetSize(NULL) == 0);
END_UNIT
/*********************
hash_multiple_test
*********************/
UNIT(hash_multiple_test)
	HashSet* set;
	int i;
	size_t maxCollisionsEver;
	float averageCollisions;
	set = HashSetCreate(STEPS, 0.7, HashFunc);
	for(i = 1 ; i < STEPS ; ++i)
	{
		ASSERT_THAT(HashSetInsert(set, (size_t)i) == ERR_OK);
	}
	HashSetStatistics(set, &maxCollisionsEver, &averageCollisions);
	printf("maxCollisionsEver = %lu, averageCollisions = %f\n", maxCollisionsEver, averageCollisions);
	HashSetForEach(set, HashPrint);
	for(i = 1 ; i < STEPS ; ++i)
	{
		ASSERT_THAT(HashSetSize(set) == STEPS - i);
		ASSERT_THAT(HashSetContains(set, i) == 1);
		ASSERT_THAT(HashSetRemove(set, i) == ERR_OK);
		ASSERT_THAT(HashSetContains(set, i) == 0);		
	}
	HashSetDestroy(set);
END_UNIT

TEST_SUITE(framework test)

	TEST(hash_create_normal)
	TEST(hash_create_capacity_zero)
	TEST(hash_create_loadFactor_zero)
	TEST(hash_insert_normal)
	TEST(hash_insert_null_set)
	TEST(hash_insert_data_zero)
	TEST(hash_insert_after_destroy)
	TEST(hash_insert_overflow)
	TEST(hash_insert_exsist_data)
	TEST(hash_remove_normal)
	TEST(hash_remove_null_set)
	TEST(hash_remove_data_zero)
	TEST(hash_remove_after_destroy)
	TEST(hash_contains_normal)
	TEST(hash_contains_null_set)
	TEST(hash_contains_data_zero)
	TEST(hash_contains_after_destroy)
	TEST(hash_contains_after_remove)
	TEST(hash_size_normal)
	TEST(hash_size_null_set)
	TEST(hash_multiple_test)
	
END_SUITE


