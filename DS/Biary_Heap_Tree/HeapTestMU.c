#include "Vector.h"
#include "Heap.h"
#include "mu_test.h"
#include <stdio.h>

/*********************/
/*VectorAddFill*/
/*********************/
int VectorAddFill(Vector* _vector, int _max)
{
	int i;
	for(i=0 ; i < _max ; ++i)
	{
		ASSERT_THAT(VectorAdd(_vector, i) == ERR_OK);
	}
	return PASS;
}
/*********************/
/*HeapInsertValueCheck*/
/*********************/
int HeapInsertValueCheck(Heap* _heap, int _max)
{
	int i, element;
	for(i=0 ; i < _max ; ++i)
	{
		ASSERT_THAT(HeapInsert(_heap, 13) == ERR_OK);
		ASSERT_THAT(HeapMax(_heap, &element) == ERR_OK);
		ASSERT_THAT(element == i);
	}
	return PASS;
}
/*********************/
/*HeapextarctValueCheck*/
/*********************/
int HeapextarctValueCheck(Heap* _heap, int _max)
{
	int i, element;
	for(i=0 ; i < _max ; ++i)
	{
		ASSERT_THAT(HeapInsert(_heap, 13) == ERR_OK);
	}
	for(i=0 ; i < _max ; ++i)
	{
		ASSERT_THAT(HeapExtractMax(_heap, &element) == ERR_OK);
		ASSERT_THAT(element == _max - 1 - i);
		ASSERT_THAT(HeapSize(_heap) == _max - i);
	}
	return PASS;
}


/******************************************************/
/*********************
heap_build
*********************/

/**heap_build_normal**/
UNIT(heap_build_normal)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	VectorAddFill(vector, 10);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapPrint(heap);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_build_null_vector**/
UNIT(heap_build_null_vector)
	Heap* heap;
	heap = HeapBuild(NULL);
	ASSERT_THAT(heap == NULL);
END_UNIT
/*********************
heap_insert/heap_max
*********************/
/**heap_insert_normal**/
UNIT(heap_insert_normal)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapInsert(heap, 13) == ERR_OK);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_insert_null_vector**/
UNIT(heap_insert_null_vector)
	ASSERT_THAT(HeapInsert(NULL, 13) == ERR_NOT_INITIALIZED);
END_UNIT
/**heap_insert_multiple_items_N_max_check**/
UNIT(heap_insert_multiple_items_N_max_check)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapInsertValueCheck(heap, 128);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_insert_after_destroy**/
UNIT(heap_insert_after_destroy)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapDestroy(heap);
	VectorDestroy(vector);
	ASSERT_THAT(HeapInsert(heap, 13) == ERR_NOT_INITIALIZED);
END_UNIT
/*********************
heap_max
*********************/
/**heap_max_normal**/
UNIT(heap_max_normal)
	size_t element;
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapInsert(heap, 13) == ERR_OK);
	ASSERT_THAT(HeapMax(heap, (int*)&element) == ERR_OK);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_max_null_vector**/
UNIT(heap_max_null_vector)
	size_t element;
	ASSERT_THAT(HeapMax(NULL, (int*)&element) == ERR_NOT_INITIALIZED);
END_UNIT
/**heap_max_null_pointer**/
UNIT(heap_max_null_pointer)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapMax(heap, NULL) == ERR_NOT_INITIALIZED);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_max_after_destroy**/
UNIT(heap_max_after_destroy)
	Heap* heap;
	Vector* vector = NULL;
	size_t element;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapDestroy(heap);
	VectorDestroy(vector);
	ASSERT_THAT(HeapMax(heap, (int*)&element) == ERR_NOT_INITIALIZED);
END_UNIT
/*********************
heap_extract_max
*********************/
/**heap_extract_normal**/
UNIT(heap_extract_normal)
	size_t element;
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapInsert(heap, 13) == ERR_OK);
	ASSERT_THAT(HeapExtractMax(heap, (int*)&element) == ERR_OK);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_extract_null_vector**/
UNIT(heap_extract_null_vector)
	size_t element;
	ASSERT_THAT(HeapExtractMax(NULL, (int*)&element) == ERR_NOT_INITIALIZED);
END_UNIT
/**heap_extract_null_pointer**/
UNIT(heap_extract_null_pointer)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapExtractMax(heap, NULL) == ERR_NOT_INITIALIZED);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_extract_after_destroy**/
UNIT(heap_extract_after_destroy)
	Heap* heap;
	Vector* vector = NULL;
	size_t element;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapDestroy(heap);
	VectorDestroy(vector);
	ASSERT_THAT(HeapExtractMax(heap, (int*)&element) == ERR_NOT_INITIALIZED);
END_UNIT
/**heap_extract_multiple_items_value_check_N_size_check**/
UNIT(heap_extract_multiple_items_value_check_N_size_check)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapextarctValueCheck(heap, 128);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/*********************
heap_size
*********************//*TODO heap size, under flow, over flow TODO*/
/**heap_size**/
UNIT(heap_size)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapInsert(heap, 13) == ERR_OK);
	ASSERT_THAT(HeapSize(heap) == 1);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT
/**heap_extract_null_vector**/
/*UNIT(heap_extract_null_vector)
	size_t element;
	ASSERT_THAT(HeapExtractMax(NULL, &element) == ERR_NOT_INITIALIZED);
END_UNIT*/
/**heap_extract_null_pointer**/
/*UNIT(heap_extract_null_pointer)
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	ASSERT_THAT(HeapExtractMax(heap, NULL) == ERR_NOT_INITIALIZED);
	HeapDestroy(heap);
	VectorDestroy(vector);
END_UNIT*/
/**heap_extract_after_destroy**/
/*UNIT(heap_insert_after_destroy)
	Heap* heap;
	Vector* vector = NULL;
	size_t element;
	vector = VectorCreate(3, 3);
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	HeapDestroy(heap);
	VectorDestroy(vector);
	ASSERT_THAT(HeapExtractMax(heap, &element) == ERR_NOT_INITIALIZED);*/
TEST_SUITE(framework test)

	TEST(heap_build_normal)
	TEST(heap_build_null_vector)
	TEST(heap_insert_normal)
	TEST(heap_insert_null_vector)
	TEST(heap_insert_multiple_items_N_max_check)
	TEST(heap_insert_after_destroy)
	TEST(heap_max_normal)
	TEST(heap_max_null_vector)
	TEST(heap_max_null_pointer)
	TEST(heap_max_after_destroy)
	TEST(heap_extract_normal)
	TEST(heap_extract_null_vector)
	TEST(heap_extract_null_pointer)
	TEST(heap_extract_after_destroy)
	TEST(heap_extract_multiple_items_value_check_N_size_check)
	TEST(heap_size)
	
END_SUITE


