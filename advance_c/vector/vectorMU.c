#include "vector.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000





/*********************/
/*VectorCreate*/
/*********************/

	/*create normal, input*/	
UNIT(vector_create_normal)
	Vector* _vector;
	_vector = Vector_Create(3, 4);
	ASSERT_THAT(_vector != NULL);
	Vector_Destroy(&_vector, NULL);
END_UNIT
	
	/*create initial size is zero*/
UNIT(vector_create_initial_size_zero)
	Vector* _vector;
	_vector = Vector_Create(0, 4);
	ASSERT_THAT(_vector != NULL);
	Vector_Destroy(&_vector, NULL);	
END_UNIT	
	/*create block size is zero*/	
UNIT(vector_create_block_size_zero)
	Vector* _vector;
	_vector = Vector_Create(5, 0);
	ASSERT_THAT(_vector != NULL);
	Vector_Destroy(&_vector, NULL);		
END_UNIT	
	/*create initial and block size are zero*/	
UNIT(vector_create_initial_N_block_size_zero)
	Vector* _vector;
	ASSERT_THAT((_vector = Vector_Create(0, 0)) == NULL);
	Vector_Destroy(&_vector, NULL);	
END_UNIT	
/*********************/
/*VectorAdd*/
/*********************/	
	/*add null vector*/
UNIT(vector_add_null_vector)
	int a = 4;
	ASSERT_THAT(Vector_Append(NULL, &a) == VECTOR_UNINITIALIZED_ERROR);	
END_UNIT	
	/*add normal*/
UNIT(vector_add_normal)
	Vector* _vector;
	int a = 4;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_SUCCESS);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*add initial size zero*/
UNIT(vector_add_initial_size_zero)
	Vector* _vector;
	int a = 4;
	_vector = Vector_Create(0, 4);
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_SUCCESS);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*add multiple items, realloc check*/
UNIT(vector_add_multiple_items)
	Vector* _vector;
	int i, arr[NUM_OF_TEST];
	_vector = Vector_Create(4, 4);
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr[i]) == VECTOR_SUCCESS);
	}
	Vector_Destroy(&_vector, NULL);		
END_UNIT
	/*add over flow- block size is zero*/
UNIT(vector_add_over_flow)
	Vector* _vector;
	int i, arr[NUM_OF_TEST];
	_vector = Vector_Create(6, 0);
	for(i = 0 ; i < 6 ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr[i]) == VECTOR_SUCCESS);
	}
	ASSERT_THAT(Vector_Append(_vector, &arr[i]) == VECTOR_OVERFLOW_EROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT	
	/*add after destroy*/
UNIT(vector_add_after_destroy)
	Vector* _vector;
	int a;
	_vector = Vector_Create(8, 4);
	Vector_Destroy(&_vector, NULL);	
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
/*********************/
/*VectorGet*/
/*********************/
	/*get normal*/
UNIT(vector_get_normal)
	int *item, a;
	Vector* _vector;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_SUCCESS);
	ASSERT_THAT(Vector_Get(_vector, 1, (void**)&item) == VECTOR_SUCCESS);
	Vector_Destroy(&_vector, NULL);	
END_UNIT

	/*get NULL vector*/
UNIT(vector_get_null_vector)
	int *item;
	ASSERT_THAT(Vector_Get(NULL, 4, (void**)&item) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
	/*get NULL pointer*/
UNIT(vector_get_null_pointer)
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	ASSERT_THAT(Vector_Get(_vector, 4, NULL) == VECTOR_UNINITIALIZED_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*get after destroy*/
UNIT(vector_get_after_destroy)
	int *item;
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	Vector_Destroy(&_vector, NULL);	
	ASSERT_THAT(Vector_Get(_vector, 4, (void**)&item) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
	/*get index equel to number of item*/
UNIT(vector_get_bad_index_equel_to_NOI)
	int *item;
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	ASSERT_THAT(Vector_Get(_vector, 1, (void**)&item) == VECTOR_INDEX_OUT_OF_BOUNDS_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*get index higher then number of item*/
UNIT(vector_get_bad_index_higher_then_NOI)
	int item;
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	ASSERT_THAT(Vector_Get(_vector, 7, (void**)&item) == VECTOR_INDEX_OUT_OF_BOUNDS_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*get check values*/
UNIT(vector_get_check_values)
	Vector* _vector;
	int i, arr[NUM_OF_TEST], *item;

	_vector = Vector_Create(4, 4);

	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		arr[i] = i;
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr[i]) == VECTOR_SUCCESS);
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Get(_vector, i + 1, (void**)&item) == VECTOR_SUCCESS);
		ASSERT_THAT(*item == i);
	}
	
	Vector_Destroy(&_vector, NULL);	
END_UNIT
/*********************/
/*VectorSet*/
/*********************/

	/*set T1 | normal input*/
UNIT(vector_set_normal)
	Vector* _vector;
	int a, b;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_SUCCESS);
	ASSERT_THAT(Vector_Set(_vector, 1, &b) == VECTOR_SUCCESS);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*set T2 | NULL vector*/
UNIT(vector_set_null_vector)
	int a; 
	ASSERT_THAT(Vector_Set(NULL, 4, &a) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
	/*set T3 | set after destroy*/
UNIT(vector_set_after_destroy)
	Vector* _vector;
	int a;
	_vector = Vector_Create(6, 4);
	Vector_Destroy(&_vector, NULL);	
	ASSERT_THAT(Vector_Set(_vector, 4, &a) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
	/*set index equel to number of item*/
UNIT(vector_set_bad_index_equel_to_NOI)
	Vector* _vector;
	int a;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Set(_vector, 1, &a) == VECTOR_INDEX_OUT_OF_BOUNDS_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*set index higher then number of item*/
UNIT(vector_set_bad_index_higher_then_NOI)
	Vector* _vector;
	int a;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Set(_vector, 10, &a) == VECTOR_INDEX_OUT_OF_BOUNDS_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*set T5 | check vector*/
UNIT(vector_set_check_values)
	Vector* _vector;
	int arr1[NUM_OF_TEST], arr2[NUM_OF_TEST], i, *item;

	_vector = Vector_Create(6, 4);
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		arr1[i] = i;
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		arr2[i] = i * 5;
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr1[i]) == VECTOR_SUCCESS);
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Set(_vector, i + 1, &arr2[i]) == VECTOR_SUCCESS);
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Get(_vector, i + 1, (void**)&item) == VECTOR_SUCCESS);
		ASSERT_THAT(*item == i * 5);
	}
	Vector_Destroy(&_vector, NULL);	
END_UNIT


/*********************/
/*VectorDelete*/
/*********************/
	/*delete normal*/
UNIT(vector_delete_normal)
	int *item, a;
	Vector* _vector;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_SUCCESS);
	ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
	Vector_Destroy(&_vector, NULL);	
END_UNIT

	/*delete NULL vector*/
UNIT(vector_delete_null_vector)
	int *item;
	ASSERT_THAT(Vector_Remove(NULL, (void**)&item) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
	/*delete NULL pointer*/
UNIT(vector_delete_null_pointer)
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	ASSERT_THAT(Vector_Remove(_vector, NULL) == VECTOR_UNINITIALIZED_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*delete delete after destroy*/
UNIT(vector_delete_after_destroy)
	int *item;
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	Vector_Destroy(&_vector, NULL);	
	ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_UNINITIALIZED_ERROR);
END_UNIT
	/*delete underflow*/
UNIT(vector_delete_underflow)
	int *item;
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_UNDERFLOW_ERROR);
	Vector_Destroy(&_vector, NULL);	
END_UNIT
	/*delete multiple delete and check values*/
UNIT(vector_delete_multiple_delete_check_values)
	Vector* _vector;
	int arr1[NUM_OF_TEST], i, *item;

	_vector = Vector_Create(6, 4);
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		arr1[i] = i;
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr1[i]) == VECTOR_SUCCESS);
	}
	
	for(i = 0 ; i < NUM_OF_TEST ; ++i)
	{
		ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
		ASSERT_THAT(*item == NUM_OF_TEST - 1 - i);
	}
	Vector_Destroy(&_vector, NULL);		
END_UNIT	
/*********************/
/*VectorItemNum*/
/*********************/
	/*itemNum normal*/
UNIT(vector_itemNum_normal)
	int a, *item;
	Vector* _vector;
	_vector = Vector_Create(6, 4);
	ASSERT_THAT(Vector_Append(_vector, &a) == VECTOR_SUCCESS);
	ASSERT_THAT(Vector_Size(_vector) == 1);
	ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
	ASSERT_THAT(Vector_Size(_vector) == 0);
	Vector_Destroy(&_vector, NULL);	
END_UNIT

	/*itemNum NULL vector*/
UNIT(vector_itemNum_null_vector)
	ASSERT_THAT(Vector_Size(NULL) == 0);
END_UNIT
	/*itemNum delete after destroy*/
UNIT(vector_itemNum_after_destroy)
	Vector* _vector;
	_vector = Vector_Create(4, 4);
	Vector_Destroy(&_vector, NULL);	
	ASSERT_THAT(Vector_Size(_vector) == 0);
END_UNIT
	/*itemNum check value after add and delete*/
UNIT(vector_itemNum_check_values)
	Vector* _vector;
	int arr1[16], i, *item;

	_vector = Vector_Create(6, 4);
	
	ASSERT_THAT(Vector_Size(_vector) == 0);
	
	for(i = 0 ; i < 16 ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr1[i]) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Size(_vector) == 16);
	
	for(i = 0 ; i < 8 ; ++i)
	{
		ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Size(_vector) == 8);
	
	for(i = 0 ; i < 8 ; ++i)
	{
		ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Size(_vector) == 0);
	
	Vector_Destroy(&_vector, NULL);	
END_UNIT	
/*****************
Vector_Capacity
*****************/
	/*capacity normal*/
UNIT(vector_capacity_normal)
	int i, *item, arr1[16];
	Vector* _vector;
	_vector = Vector_Create(3, 3);
	
	ASSERT_THAT(Vector_Capacity(_vector) == 3);
	
	for(i = 0 ; i < 4 ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr1[i]) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Capacity(_vector) == 6);
	
	for(i = 0 ; i < 3 ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr1[i]) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Capacity(_vector) == 9);
	
	for(i = 0 ; i < 4 ; ++i)
	{
		ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Capacity(_vector) == 6);
	
	for(i = 0 ; i < 3 ; ++i)
	{
		ASSERT_THAT(Vector_Remove(_vector, (void**)&item) == VECTOR_SUCCESS);
	}
	
	ASSERT_THAT(Vector_Capacity(_vector) == 3);
	
	Vector_Destroy(&_vector, NULL);	
END_UNIT

/*****************
Vector_ForEach
*****************/

int	Found(void* _element, size_t _index, void* _context)
{
	char *ele, *con;
	
	ele = _element;
	con = _context;

	if(*ele == *con)
	{
		*con -= 1;
		return 0;
	}
	
	return 1;
}



	/*ForEach normal*/
UNIT(vector_for_each_normal)
	int i, arr1[99], isFound;
	Vector* _vector;
	
	_vector = Vector_Create(6, 4);
	
	for(i = 0 ; i < 99 ; ++i)
	{
		arr1[i] = i;
	}
	
	for(i = 0 ; i < 99 ; ++i)
	{
		ASSERT_THAT(Vector_Append(_vector, &arr1[i]) == VECTOR_SUCCESS);
	}
	
	for(i = 0 ; i < 99 ; ++i)
	{
		isFound = i;
		/*printf("i = %d\n", i);*/
		ASSERT_THAT(Vector_ForEach(_vector, Found, &isFound) == 99);
		/*printf("isFound = %d\n\n", isFound);*/
		
		ASSERT_THAT(isFound != i);
	}
	
	i = isFound = -1;
	ASSERT_THAT(Vector_ForEach(_vector, Found, &isFound) == 99);
	ASSERT_THAT(isFound == i);
	
	i = isFound = 100;
	ASSERT_THAT(Vector_ForEach(_vector, Found, &isFound) == 99);
	ASSERT_THAT(isFound == i);
	
	
	
	Vector_Destroy(&_vector, NULL);	
END_UNIT


TEST_SUITE(framework test)
	TEST(vector_create_normal)
	TEST(vector_create_initial_size_zero)
	TEST(vector_create_block_size_zero)
	TEST(vector_create_initial_N_block_size_zero)
	
	TEST(vector_add_normal)
	TEST(vector_add_null_vector)
	TEST(vector_add_initial_size_zero)
	TEST(vector_add_multiple_items)
	TEST(vector_add_over_flow)
	TEST(vector_add_after_destroy)

	TEST(vector_get_normal)
	TEST(vector_get_null_vector)
	TEST(vector_get_null_pointer)
	TEST(vector_get_after_destroy)
	TEST(vector_get_bad_index_equel_to_NOI)
	TEST(vector_get_bad_index_higher_then_NOI)
	TEST(vector_get_check_values)

	TEST(vector_set_normal)
	TEST(vector_set_null_vector)
	TEST(vector_set_after_destroy)
	TEST(vector_set_bad_index_equel_to_NOI)
	TEST(vector_set_bad_index_higher_then_NOI)
	TEST(vector_set_check_values)
	
	TEST(vector_delete_normal)
	TEST(vector_delete_null_vector)
	TEST(vector_delete_null_pointer)
	TEST(vector_delete_after_destroy)
	TEST(vector_delete_underflow)
	TEST(vector_delete_multiple_delete_check_values)
	
	TEST(vector_itemNum_normal)
	TEST(vector_itemNum_null_vector)
	TEST(vector_itemNum_after_destroy)
	TEST(vector_itemNum_check_values)
	
	TEST(vector_capacity_normal)
	
	TEST(vector_for_each_normal)
END_SUITE

