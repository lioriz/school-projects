#include <stdio.h>

#include "log.h"
#include "executor.h"
#include "mu_test.h"

/***************************************************************************************/


int func1(void* _contex)
{
    int* num = (int*)_contex;

    printf("func1 \n");
    --*num;

    return *num;
}

int func2(void* _contex)
{
    int* num = (int*)_contex;

    printf("func2 \n");
    --*num;

    return *num;
}

int func3(void* _contex)
{
    int* num = (int*)_contex;

    printf("func3 \n");
    --*num;

    return *num;
}

int func4(void* _contex)
{
    int* num = (int*)_contex;

    printf("func4 \n");
    --*num;

    return *num;
}

int func5(void* _contex)
{
    int* num = (int*)_contex;

    printf("func5 \n");
    --*num;

    return *num;
}

int func6(void* _contex)
{
    Executor* exe = (Executor*)_contex;

    return ExecutorPause(exe);
}

/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_tests)
	
    Executor* exe;
    int i, arr[] = {1,2,3,4,5};
    TaskFunc func[] = {func1,func2,func3,func4,func5};

    LogInit("config.txt");

    exe = ExecutorCreate();

    for(i = 0 ; i < 5 ; ++i)
    {
        ExecutorAppend(exe, func[i], &arr[i], arr[i]);
    }
/*
    ExecutorAppend(exe, func6, exe, 3);
*/
    ExecutorRun(exe);

    ExecutorDestroy(&exe);

    LogClose();

END_UNIT



TEST_SUITE(framework test)

	TEST(normal_tests)

END_SUITE

