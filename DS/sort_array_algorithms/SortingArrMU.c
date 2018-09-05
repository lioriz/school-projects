#include <stdio.h>

#include "SortingArr.h"
#include "mu_test.h"

#define steps 128

typedef enum{
	UNSORTED = 0, 
	SORTED = 1  
}Status;

/*********************
ArrayInput
*********************/
void ArrayInput(int* _arr, size_t* _len, char* _func)
{
	int i;
	printf("\n    %s  \n\n", _func);
	do
	{
		printf("Please enter array size lower then 128.\n");
		scanf("%lu", _len);
	}
	while(*_len >= 128);
	printf("Please enter the elements:\n");
	for(i = 0 ; i < *_len ; ++i)
	{
		scanf("%d", &_arr[i]);
	}
}
/*********************
SortStatus
*********************/
Status SortStatus(int* _arr, size_t _len)
{
	int i;
	Status isSorted = SORTED;
	for(i = 1 ; i < _len ; ++i)
	{
		if(_arr[i - 1] > _arr[i])
			{
				isSorted = UNSORTED;
			}
	}
	return isSorted;
}
/*********************
PrintArray
*********************/
void PrintArray(int* _arr, size_t _len)
{
	int i;
	printf("\n");
	for(i = 0 ; i < _len ; ++i)
	{
		printf("%d ", _arr[i]);
	}
	printf("\n\n");
}


/************************************************
*************************************************
*************************************************
*************************************************/


/*********************
bubble_sort
*********************/
/**bubble_sort**/
UNIT(bubble_sort)
	int arr[128] = {0};
	size_t len = 0;
	ArrayInput(arr, &len, "bubble_sort");
	PrintArray(arr, len);
	ASSERT_THAT(BubbleSort (arr, len) == ERR_OK);
	PrintArray(arr, len);
	ASSERT_THAT(SortStatus(arr, len) == SORTED);
END_UNIT

/*********************
shake_sort
*********************/
/**shake_sort**/
UNIT(shake_sort)
	int arr[128] = {0};
	size_t len = 0;
	ArrayInput(arr, &len, "shake_sort");
	PrintArray(arr, len);
	ASSERT_THAT(ShakeSort (arr, len) == ERR_OK);
	PrintArray(arr, len);
	ASSERT_THAT(SortStatus(arr, len) == SORTED);
END_UNIT

/*********************
insertion_sort
*********************/
/**insertion_sort**/
UNIT(insertion_sort)
	int arr[128] = {0};
	size_t len = 0;
	ArrayInput(arr, &len, "insertion_sort");
	PrintArray(arr, len);
	ASSERT_THAT(InsertionSort (arr, len) == ERR_OK);
	PrintArray(arr, len);
	ASSERT_THAT(SortStatus(arr, len) == SORTED);
END_UNIT

/*********************
quick_sort
*********************/
/**quick_sort**/
UNIT(quick_sort)
	int arr[128] = {0};
	size_t len = 0;
	ArrayInput(arr, &len, "quick_sort");
	PrintArray(arr, len);
	ASSERT_THAT(QuickSort (arr, len) == ERR_OK);
	PrintArray(arr, len);
	ASSERT_THAT(SortStatus(arr, len) == SORTED);
END_UNIT

TEST_SUITE(framework test)
	
	TEST(bubble_sort)
	TEST(shake_sort)
	TEST(insertion_sort)
	TEST(quick_sort)
		
END_SUITE


