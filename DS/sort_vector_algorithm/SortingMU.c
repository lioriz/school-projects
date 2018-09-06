#include <stdio.h>

#include "Sorting.h"
#include "mu_test.h"


/*********************
KeyCompare
*********************/
static int Acsending(int _first, int _second)
{
	return _second - _first;
}

static  int Descending(int _first, int _second)
{
	return _first - _second;
}

/*********************
VectorInput
*********************/
static void VectorInput(Vector* _vec, char* _funcName)
{
	int i, len, element;
	
	printf("\n*******************************************\n    %s  \n\n", _funcName);
	
	printf("Please enter vector size.\n");
	scanf("%d", &len);
	
	printf("Please enter the elements:\n");
	
	for(i = 0 ; i < len ; ++i)
	{
		scanf("%d", &element);
		VectorAdd(_vec, element);
	}
}
/*********************
PrintVector
*********************/
static void PrintVector(Vector* _vec)
{
	int i, element;
	size_t len;
	printf("\n");

	VectorItemsNum(_vec, &len);
	for(i = 0 ; i < len ; ++i)
	{
		VectorGet(_vec, i, &element);
		printf("%d ", element);
	}
	
	printf("\n\n");
}
/*********************
SortStatus
*********************/
static Status SortStatus(Vector* _vec, KeyCompare _func)
{
	int i, first, second;
	size_t len;
	Status isSorted = SORTED;
	
	VectorItemsNum(_vec, &len);
	for(i = 1 ; i < len ; ++i)
	{
		VectorGet(_vec, i - 1, &first);
		VectorGet(_vec, i, &second);
		
		if(_func(first, second) < 0)
			{
				isSorted = UNSORTED;
				break;
			}
	}
	
	return isSorted;
}


/************************************************
*************************************************
*************************************************
*************************************************/


/*********************
bubble_sort
*********************/
/**bubble_sort_acsending**/
UNIT(bubble_sort_acsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "bubble_sort_acsending");
	PrintVector(vec);
	ASSERT_THAT(BubbleSort (vec, Acsending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Acsending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/**bubble_sort_decsending**/
UNIT(bubble_sort_decsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "bubble_sort_decsending");
	PrintVector(vec);
	ASSERT_THAT(BubbleSort (vec, Descending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Descending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/*********************
shake_sort
*********************/
/**shake_sort_acsending**/
UNIT(shake_sort_acsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "shake_sort_acsending");
	PrintVector(vec);
	ASSERT_THAT(ShakeSort (vec, Acsending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Acsending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/**shake_sort_decsending**/
UNIT(shake_sort_decsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "shake_sort_decsending");
	PrintVector(vec);
	ASSERT_THAT(ShakeSort (vec, Descending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Descending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/*********************
insertion_sort
*********************/
/**insertion_sort_acsending**/
UNIT(insertion_sort_acsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "insertion_sort_acsending");
	PrintVector(vec);
	ASSERT_THAT(InsertionSort (vec, Acsending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Acsending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/**insertion_sort_decsending**/
UNIT(insertion_sort_decsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "insertion_sort_decsending");
	PrintVector(vec);
	ASSERT_THAT(InsertionSort (vec, Descending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Descending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/*********************
quick_sort
*********************/
/**quick_sort_acsending**/
UNIT(quick_sort_acsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "quick_sort_acsending");
	PrintVector(vec);
	ASSERT_THAT(QuickSort (vec, Acsending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Acsending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/**quick_sort_decsending**/
UNIT(quick_sort_decsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "quick_sort_decsending");
	PrintVector(vec);
	ASSERT_THAT(QuickSort (vec, Descending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Descending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/*********************
merge_sort
*********************/
/**merge_sort_acsending**/
UNIT(merge_sort_acsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "merge_sort_acsending");
	PrintVector(vec);
	ASSERT_THAT(MergeSort (vec, Acsending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Acsending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/**merge_sort_decsending**/
UNIT(merge_sort_decsending)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "merge_sort_decsending");
	PrintVector(vec);
	ASSERT_THAT(MergeSort (vec, Descending) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Descending) == SORTED);
	VectorDestroy(vec);
END_UNIT
/*********************
counting_sort
*********************/
/**counting_sort**/
UNIT(counting_sort)
	Vector* vec;
	vec = VectorCreate(3, 3);
	VectorInput(vec, "counting_sort-max_value_9");
	PrintVector(vec);
	ASSERT_THAT(CountingSort (vec, 9) == ERR_OK);
	PrintVector(vec);
	ASSERT_THAT(SortStatus(vec, Acsending) == SORTED);
	VectorDestroy(vec);
END_UNIT

TEST_SUITE(framework test)
	
	/*TEST(bubble_sort_acsending)
	TEST(bubble_sort_decsending)
	TEST(shake_sort_acsending)
	TEST(shake_sort_decsending)
	TEST(insertion_sort_acsending)
	TEST(insertion_sort_decsending)
	TEST(quick_sort_acsending)
	TEST(quick_sort_decsending)
	TEST(merge_sort_acsending)
	TEST(merge_sort_decsending)*/
	TEST(counting_sort)
			
END_SUITE


