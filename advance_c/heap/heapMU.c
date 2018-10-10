#include "vector.h"
#include "Heap.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000
/*********************/
/*MaxUp*/
/*********************/
int	MaxUp(const void *_left, const void *_right)
{
	return (*(int*)_left < *(int*)_right);
}
/*********************/
/*MinUp*/
/*********************/
int	MinUp(const void *_left, const void *_right)
{
	return (*(int*)_left > *(int*)_right);
}
/*********************/
/*SortMaxUp*/
/*********************/
int	SortMaxUp(const void *_left, const void *_right)
{
	return (*(int*)_left > *(int*)_right);
}
/*********************/
/*SortMinUp*/
/*********************/
int	SortMinUp(const void *_left, const void *_right)
{
	return (*(int*)_left < *(int*)_right);
}
/*********************/
/*ArrInit*/
/*********************/
void ArrInit(int* _arr, int _size)
{
	int i;
	
	for(i = 0 ; i < _size ; ++i)
	{
		_arr[i] = i + 1;
	}
}
/*********************/
/*VectorInit*/
/*********************/
void VectorInit(Vector* _vector, int* _arr, int size)
{
	int i;

	for(i = 0 ; i < size ; ++i)
	{
		Vector_Append(_vector, &_arr[i]);
	}
}
/*********************/
/*PrintHeap*/
/*********************/
int	PrintHeap(const void *_elem, void * _context)
{
	printf("%d\n", *(int*)_elem);
	return 1;
}
/***************************************************************************************/
/*********************/
/*normal_tests*/
/*********************/

UNIT(normal_tests)
	
	Vector* vector;
	Vector* vectorDes;
	Heap* heap;
	int arr[11];
	const void* item;
		
	ArrInit(arr, 10);
	vector = vectorDes = Vector_Create(3, 4);
	
	VectorInit(vector, arr, 10);
	heap = Heap_Build(vector, MaxUp);
	ASSERT_THAT(heap != NULL);
	
	Heap_ForEach(heap, PrintHeap, NULL);
	
	item = Heap_Peek(heap);
	ASSERT_THAT(*(int*)item == 10);
	
	item = Heap_Extract(heap);
	ASSERT_THAT(*(int*)item == 10);
	
	ASSERT_THAT(Heap_Insert(heap, &arr[10]) == HEAP_SUCCESS);
	
	ASSERT_THAT(Heap_Size(heap) == 10);
	
	vectorDes = Heap_Destroy(&heap);
	Vector_Destroy(&vectorDes, NULL);
	ASSERT_THAT(heap == NULL);
	ASSERT_THAT(vectorDes == NULL);

END_UNIT

/*********************/
/*null_tests*/
/*********************/

UNIT(null_tests)
	
	Vector* vector;
	Heap* heap;
	int element;
	const void* item;

	vector = Vector_Create(3, 4);
	
	heap = Heap_Build(vector, NULL);
	ASSERT_THAT(heap == NULL);

	heap = Heap_Build(NULL, MaxUp);
	ASSERT_THAT(heap == NULL);
	
	heap = Heap_Build(vector, MaxUp);
	ASSERT_THAT(Heap_Insert(NULL, &element) == HEAP_NOT_INITIALIZED);
	ASSERT_THAT(Heap_Insert(heap, NULL) == HEAP_ELEMENT_NOT_INITIALIZED);

	item = Heap_Peek(NULL);
	ASSERT_THAT(item == NULL);

	item = Heap_Extract(NULL);
	ASSERT_THAT(item == NULL);
	
	ASSERT_THAT(Heap_Size(NULL) == 0);

	Heap_Destroy(&heap);
	Vector_Destroy(&vector, NULL);

END_UNIT

/*********************/
/*heap_build_check_value*/
/*********************/
UNIT(heap_build_check_value)

	Vector* vector;
	Heap* heap;
	int arr[10], arrTest[] = {999,10,9,7,8,5,6,3,1,4,2}, *item;
	size_t i;
	
	ArrInit(arr, 10);
	vector = Vector_Create(3, 4);
	VectorInit(vector, arr, 10);
	heap = Heap_Build(vector, MaxUp);
	
	for(i = 1 ; i <= 10 ; ++i)
	{
		Vector_Get(vector, i, (void**)&item);
		ASSERT_THAT(*item == arrTest[i]);
	}
	
	Heap_Destroy(&heap);
	Vector_Destroy(&vector, NULL);

END_UNIT

/*********************/
/*heap_insert_check_value*/
/*********************/

UNIT(heap_insert_check_value)

	Vector* vector;
	Heap* heap;
	int arr[10], arrTest[] = {999,10,9,6,7,8,3,5,1,4,2}, *item;
	size_t i;
	
	ArrInit(arr, 5);
	vector = Vector_Create(3, 4);
	VectorInit(vector, arr, 5);
	heap = Heap_Build(vector, MaxUp);

	for(i = 0 ; i < 5 ; ++i)
	{
		arr[i + 5] = i + 6;
		Heap_Insert(heap, &arr[i + 5]);
	}
		
	for(i = 1 ; i <= 10 ; ++i)
	{
		Vector_Get(vector, i, (void**)&item);
		ASSERT_THAT(*item == arrTest[i]);
	}
	
	Heap_Destroy(&heap);
	Vector_Destroy(&vector, NULL);

END_UNIT

/*********************/
/*heap_peek_extract_size_check_value*/
/*********************/
UNIT(heap_peek_extract_size_check_value)

	Vector* vector;
	Heap* heap;
	int arr[10];
	size_t i;
	const void* item;
	
	ArrInit(arr, 10);
	vector = Vector_Create(3, 4);
	VectorInit(vector, arr, 10);
	heap = Heap_Build(vector, MaxUp);
	
	for(i = 10 ; i <= 1 ; --i)
	{
		item = Heap_Peek(heap);
		ASSERT_THAT(*(int*)item == i);
		
		ASSERT_THAT(Heap_Size(heap) == i);
		
		item = Heap_Extract(heap);
		ASSERT_THAT(*(int*)item == i);
	}
	
	Heap_Destroy(&heap);
	Vector_Destroy(&vector, NULL);

END_UNIT

/*********************/
/*heap_sort*/
/*********************/
UNIT(heap_sort)

	Vector* vector;
	int arr[10];
	Heap* heap;
	
	ArrInit(arr, 10);
	vector = Vector_Create(3, 4);
	VectorInit(vector, arr, 10);
	heap = Heap_Build(vector, MaxUp);

	Heap_Sort(vector, SortMaxUp);
	Heap_ForEach(heap, PrintHeap, NULL);

	printf("\n\n\n");

	Heap_Sort(vector, SortMinUp);
	Heap_ForEach(heap, PrintHeap, NULL);
	
	Heap_Destroy(&heap);
	Vector_Destroy(&vector, NULL);

END_UNIT



TEST_SUITE(framework test)

	TEST(normal_tests)
	TEST(null_tests)
	TEST(heap_build_check_value)
	TEST(heap_insert_check_value)
	TEST(heap_peek_extract_size_check_value)
	TEST(heap_sort)

END_SUITE

