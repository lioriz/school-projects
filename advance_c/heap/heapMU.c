#include "vector.h"
#include "Heap.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000

int	Less(const void *_left, const void *_right)
{
	return (*(int*)_left < *(int*)_right);
}

void ArrInit(int* _arr, int _size)
{
	int i;
	
	for(i = 0 ; i < _size ; ++i)
	{
		_arr[i] = i;
	}
}

void VectorInit(Vector* _vector, int* _arr, int size)
{
	int i;

	for(i = 0 ; i < size ; ++i)
	{
		Vector_Append(_vector, &_arr[i]);
	}
}
/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_tests)
	
	Vector* vector;
	Heap* heap;
	int arr[10];
	
	ArrInit(arr, 10);
	vector = Vector_Create(3, 4);
	heap = Heap_Build(vector, Less);
	VectorInit(vector, arr, 10);
	ASSERT_THAT(heap != NULL);
	

	Vector_Destroy(&vector, NULL);

END_UNIT
	
/*********************/
/*null_tests*/
/*********************/

UNIT(null_tests)
	
	Vector* vector;
	Heap* heap;

	vector = Vector_Create(3, 4);
	
	heap = Heap_Build(vector, NULL);
	ASSERT_THAT(heap == NULL);

	heap = Heap_Build(NULL, Less);
	ASSERT_THAT(heap == NULL);

	Vector_Destroy(&vector, NULL);

END_UNIT





TEST_SUITE(framework test)

	TEST(normal_tests)
	TEST(null_tests)

END_SUITE

