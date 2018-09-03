#include <stdio.h>
#include "HashSet.h"
#include "mu_test.h"
size_t HashFunc(size_t val)
{
	return (val*2)+1;
}
void Print(size_t _data)
{
	printf("%lu ",_data);
}


UNIT(create_capacity0)
	HashSet* set=NULL;
	set=HashSetCreate(0,0.7,HashFunc);
	ASSERT_THAT(set==NULL);
END_UNIT

UNIT(create_invalid_loud)
	HashSet* set=NULL;
	set=HashSetCreate(5,0,HashFunc);
	ASSERT_THAT(set==NULL);
	set=HashSetCreate(5,2.3,HashFunc);
	ASSERT_THAT(set==NULL);
END_UNIT

UNIT(create_null_func)
	HashSet* set=NULL;
	set=HashSetCreate(6,0.7,NULL);
	ASSERT_THAT(set==NULL);
END_UNIT

UNIT(create_normal)
	HashSet* set=NULL;
	set=HashSetCreate(6,0.7,HashFunc);
	ASSERT_THAT(set!=NULL);
	HashSetDestroy(set);
END_UNIT

UNIT(insert_null_magic)
	HashSet* set=NULL;
	ASSERT_THAT(HashSetInsert(set,4) == ERR_NOT_INITIALIZED);
	set=HashSetCreate(6,0.7,HashFunc);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetInsert(set,4) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(insert_ok_noitems_overflow_exist_forEach)
	HashSet* set=NULL;
	set=HashSetCreate(3,0.7,HashFunc);
	ASSERT_THAT(HashSetInsert(set,4) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,8) == ERR_OK);
	ASSERT_THAT(HashSetSize(set) == 2);
	ASSERT_THAT(HashSetInsert(set,8) == ERR_ALREADY_EXISTS);
	ASSERT_THAT(HashSetInsert(set,9) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,3) == ERR_OVERFLOW);
	ASSERT_THAT(HashSetSize(set) == 3);
	HashSetForEach(set,Print);
	HashSetDestroy(set);
END_UNIT

UNIT(remove_null_magic)
	HashSet* set=NULL;
	ASSERT_THAT(HashSetRemove(set,4) == ERR_NOT_INITIALIZED);
	set=HashSetCreate(6,0.7,HashFunc);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetRemove(set,4) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(remove_ok_noitems_notexist_forEach)
	HashSet* set=NULL;
	set=HashSetCreate(3,0.7,HashFunc);
	ASSERT_THAT(HashSetInsert(set,4) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,8) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,9) == ERR_OK);
	ASSERT_THAT(HashSetRemove(set,8) == ERR_OK);
	ASSERT_THAT(HashSetSize(set) == 2);
	ASSERT_THAT(HashSetRemove(set,8) == ERR_NOT_FOUND);
	ASSERT_THAT(HashSetInsert(set,6) == ERR_OK);
	ASSERT_THAT(HashSetSize(set) == 3);
	ASSERT_THAT(HashSetRemove(set,4) == ERR_OK);
	HashSetForEach(set,Print);
	HashSetDestroy(set);
END_UNIT

UNIT(contains_null_magic)
	HashSet* set=NULL;
	ASSERT_THAT(HashSetContains(set,4) == 0);
	set=HashSetCreate(6,0.7,HashFunc);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetContains(set,4) == 0);
END_UNIT

UNIT(contains_empty_0_1_afteremove)
	HashSet* set=NULL;
	set=HashSetCreate(3,0.7,HashFunc);
	ASSERT_THAT(HashSetContains(set,4) == 0);
	ASSERT_THAT(HashSetInsert(set,4) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,8) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,9) == ERR_OK);
	ASSERT_THAT(HashSetContains(set,4) == 1);
	ASSERT_THAT(HashSetContains(set,7) == 0);
	ASSERT_THAT(HashSetRemove(set,4) == ERR_OK);
	ASSERT_THAT(HashSetContains(set,4) == 0);
	HashSetDestroy(set);
END_UNIT

UNIT(statistics_null_magic_nullmax_nullave)
	HashSet* set=NULL;
	size_t max;
	float ave;
	ASSERT_THAT(HashSetStatistics(set,&max,&ave) == ERR_NOT_INITIALIZED);
	set=HashSetCreate(3,0.7,HashFunc);
	ASSERT_THAT(HashSetStatistics(set,NULL,&ave) == ERR_NOT_INITIALIZED);
	ASSERT_THAT(HashSetStatistics(set,&max,NULL) == ERR_NOT_INITIALIZED);
	HashSetDestroy(set);
	ASSERT_THAT(HashSetStatistics(set,&max,&ave) == ERR_NOT_INITIALIZED);
END_UNIT

UNIT(statistics_ok_max_ave)
	HashSet* set=NULL;
	size_t max;
	float ave;
	set=HashSetCreate(3,0.7,HashFunc);
	ASSERT_THAT(HashSetInsert(set,4) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,9) == ERR_OK);
	ASSERT_THAT(HashSetInsert(set,14) == ERR_OK);
	ASSERT_THAT(HashSetStatistics(set,&max,&ave) == ERR_OK);
	ASSERT_THAT(ave == 1);
	ASSERT_THAT(max == 2);
	HashSetDestroy(set);
END_UNIT

TEST_SUITE(hash set tests)
	TEST(create_capacity0)
	TEST(create_invalid_loud)
	TEST(create_null_func)
	TEST(create_normal)
	TEST(insert_null_magic)
	TEST(insert_ok_noitems_overflow_exist_forEach)
	TEST(remove_null_magic)
	TEST(remove_ok_noitems_notexist_forEach)
	TEST(contains_null_magic)
	TEST(contains_empty_0_1_afteremove)
	TEST(statistics_null_magic_nullmax_nullave)
	TEST(statistics_ok_max_ave)
END_SUITE


