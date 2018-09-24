#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Sorting.h"
#include "mu_test.h"

#define EVEN_STEPS 16000
#define ODD_STEPS 16001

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
static void VectorInput(Vector* _vecEven, Vector* _vecOdd, char* _funcName)
{
	int i, element;
	
	printf("\n****************************************************\n    %s  \n\n", _funcName);
	
	srand (time(NULL));
	for(i = 0 ; i < EVEN_STEPS ; ++i)
	{
		element = rand() % 1000;     /*element in the range 0 to 999*/
		VectorAdd(_vecEven, element);
	}
	
	for(i = 0 ; i < ODD_STEPS ; ++i)
	{
		element = rand() % 1000;     
		VectorAdd(_vecOdd, element);
	}
}

/*********************
VectorTestInput
*********************/
/*static void VectorTestInput(Vector* _vecEven, Vector* _vecOdd, char* _funcName)
{
	int i, element;
	
	printf("\n**************************TEST**********************\n    %s  \n\n", _funcName);
	
	srand (time(NULL));
	for(i = 0 ; i < 8 ; ++i)
	{
		element = rand() % 6 + 1;     
		VectorAdd(_vecEven, element);
	}
	
	for(i = 0 ; i < 7 ; ++i)
	{
		element = rand() % 6 + 1;     
		VectorAdd(_vecOdd, element);
	}
}*/

/*********************
PrintVector
*********************/
/*static void PrintVector(Vector* _vec)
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
}*/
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
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "bubble_sort_acsending");
	
	t = clock();
	ASSERT_THAT(BubbleSort (vecEven, Acsending) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("bubble_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(BubbleSort (vecOdd, Acsending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/**bubble_sort_decsending**/
UNIT(bubble_sort_decsending)
	Vector* vecEven;
	Vector* vecOdd;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "bubble_sort_decsending");
	
	ASSERT_THAT(BubbleSort (vecEven, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecEven, Descending) == SORTED);
	
	ASSERT_THAT(BubbleSort (vecOdd, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Descending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/*********************
shake_sort
*********************/
/**shake_sort_acsending**/
UNIT(shake_sort_acsending)
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "shake_sort_acsending");
	
	t = clock();
	ASSERT_THAT(ShakeSort (vecEven, Acsending) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("shake_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(ShakeSort (vecOdd, Acsending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/**shake_sort_decsending**/
UNIT(shake_sort_decsending)
	Vector* vecEven;
	Vector* vecOdd;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "shake_sort_decsending");
	
	ASSERT_THAT(ShakeSort (vecEven, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecEven, Descending) == SORTED);
	
	ASSERT_THAT(ShakeSort (vecOdd, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Descending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/*********************
insertion_sort
*********************/
/**insertion_sort_acsending**/
UNIT(insertion_sort_acsending)
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "insertion_sort_acsending");
	
	t = clock();
	ASSERT_THAT(InsertionSort (vecEven, Acsending) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("insertion_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(InsertionSort (vecOdd, Acsending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/**insertion_sort_decsending**/
UNIT(insertion_sort_decsending)
	Vector* vecEven;
	Vector* vecOdd;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "insertion_sort_decsending");
	
	ASSERT_THAT(InsertionSort (vecEven, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecEven, Descending) == SORTED);
	
	ASSERT_THAT(InsertionSort (vecOdd, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Descending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/*********************
quick_sort
*********************/
/**quick_sort_acsending**/
UNIT(quick_sort_acsending)
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "quick_sort_acsending");
	
	t = clock();
	ASSERT_THAT(QuickSort (vecEven, Acsending) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("quick_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(QuickSort (vecOdd, Acsending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/**quick_sort_decsending**/
UNIT(quick_sort_decsending)
	Vector* vecEven;
	Vector* vecOdd;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "quick_sort_decsending");
	
	ASSERT_THAT(QuickSort (vecEven, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecEven, Descending) == SORTED);
	
	ASSERT_THAT(QuickSort (vecOdd, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Descending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/*********************
merge_sort
*********************/
/**merge_sort_acsending**/
UNIT(merge_sort_acsending)
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "merge_sort_acsending");
	
	t = clock();
	ASSERT_THAT(MergeSort (vecEven, Acsending) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("merge_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(MergeSort (vecOdd, Acsending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/**merge_sort_decsending**/
UNIT(merge_sort_decsending)
	Vector* vecEven;
	Vector* vecOdd;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "merge_sort_decsending");
	
	ASSERT_THAT(MergeSort (vecEven, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecEven, Descending) == SORTED);
	
	ASSERT_THAT(MergeSort (vecOdd, Descending) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Descending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/*********************
counting_sort
*********************/
/**counting_sort**/
UNIT(counting_sort)
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "counting_sort");
	
	t = clock();
	ASSERT_THAT(CountingSort (vecEven, 999) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("counting_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(CountingSort (vecOdd, 999) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT
/*********************
radix_sort
*********************/
/**radix_sort**/
UNIT(radix_sort)
	Vector* vecEven;
	Vector* vecOdd;
	clock_t t;
	
	vecEven = VectorCreate(3, 3);
	vecOdd = VectorCreate(3, 3);
	
	VectorInput(vecEven, vecOdd, "radix_sort");
	
	t = clock();
	ASSERT_THAT(RadixSort (vecEven, 10, 3) == ERR_OK);
	t = clock() - t;
	ASSERT_THAT(SortStatus(vecEven, Acsending) == SORTED);
	printf ("radix_sort (%f seconds).\n", ((float)t)/CLOCKS_PER_SEC);
	
	ASSERT_THAT(RadixSort (vecOdd, 10, 3) == ERR_OK);
	ASSERT_THAT(SortStatus(vecOdd, Acsending) == SORTED);
	
	VectorDestroy(vecEven);
	VectorDestroy(vecOdd);
END_UNIT



/*********************************************/
TEST_SUITE(framework test)
	
	/*TEST(bubble_sort_acsending)
	TEST(bubble_sort_decsending)
	TEST(shake_sort_acsending)
	TEST(shake_sort_decsending)*/
	TEST(insertion_sort_acsending)
	TEST(insertion_sort_decsending)
	/*TEST(quick_sort_acsending)
	TEST(quick_sort_decsending)
	TEST(merge_sort_acsending)
	TEST(merge_sort_decsending)
	TEST(counting_sort)
	TEST(radix_sort)*/
			
END_SUITE


