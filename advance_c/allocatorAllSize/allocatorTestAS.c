#include <stdio.h>

#include "allocatorAS.h"
#include "mu_test.h"

int main()
{

    return 0;
}



/*
UNIT(normal_test)
	
    Pool* pool = NULL;
    int* mal = NULL;

    pool = PoolCreate(sizeof(int), 4);
    ASSERT_THAT(pool != NULL);
    ASSERT_THAT(NumOfBufs(pool) == 4);

    mal = MyMalloc(pool);
    ASSERT_THAT(mal != NULL);
    ASSERT_THAT(NumOfBufs(pool) == 3);

    MyFree(pool, mal);
    ASSERT_THAT(NumOfBufs(pool) == 4);
	
    PoolDestroy(pool);

END_UNIT

UNIT(multiple)
	
    Pool* pool = NULL;
    int *mal[10] = {NULL}, i, *t;

    pool = PoolCreate(sizeof(int), 10);
    ASSERT_THAT(NumOfBufs(pool) == 10);

    for(i = 0 ; i < 10 ; ++i)
    {
        mal[i] = MyMalloc(pool);
        ASSERT_THAT(NumOfBufs(pool) == 10 - 1 - i);
        *mal[i] = i;
    }

    for(i = 0 ; i < 5 ; ++i)
    {
        t = MyMalloc(pool);
        ASSERT_THAT(t == NULL);
        ASSERT_THAT(NumOfBufs(pool) == 0);
    }

    for(i = 0 ; i < 10 ; ++i)
    {
        ASSERT_THAT(*mal[i] == i);
        MyFree(pool, mal[i]);
        ASSERT_THAT(NumOfBufs(pool) == 0 + 1 + i);
    }

    for(i = 0 ; i < 10 ; ++i)
    {
        MyFree(pool, mal[i]);
    }

    PoolDestroy(pool);

END_UNIT

UNIT(malloc_n_free)
	
    Pool* pool = NULL;
    int *mal1[10] = {NULL}, i, *mal2[4], ref[] = {0,1,90,3,91,5,92,7,93,9};

    pool = PoolCreate(sizeof(int), 10);

    for(i = 0 ; i < 10 ; ++i)
    {
        mal1[i] = MyMalloc(pool);
        *mal1[i] = i;
    }

    MyFree(pool, mal1[8]);
    MyFree(pool, mal1[6]);
    MyFree(pool, mal1[4]);
    MyFree(pool, mal1[2]);

    for(i = 0 ; i < 4 ; ++i)
    {
        mal2[i] = MyMalloc(pool);
        *mal2[i] = 90 + i;
    }

    for(i = 0 ; i < 10 ; ++i)
    {
        ASSERT_THAT(*mal1[i] == ref[i]);
    }

    PoolDestroy(pool);

END_UNIT



TEST_SUITE(framework test)
	
	TEST(normal_test)
    TEST(multiple)
    TEST(malloc_n_free)

END_SUITE
*/