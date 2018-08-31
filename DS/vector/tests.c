#include "vector.h"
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
/*ChackAddVector*/
/*********************/
int CheckAddVector(Vector* _vector, int _max)
{
	int i, item;
	for(i = 0 ; i < _max ; ++i)
	{
		ASSERT_THAT(VectorGet(_vector, (size_t)i, &item) == ERR_OK);
		ASSERT_THAT(item == i);
	}
	return PASS;
}
/*********************/
/*VectorSetFill*/
/*********************/
int VectorSetFill(Vector* _vector, int _max)
{
	int i;
	for(i=0 ; i < _max ; ++i)
	{
		ASSERT_THAT(VectorSet(_vector, (size_t)i, i * 7) == ERR_OK);
	}
	return PASS;
}
/*********************/
/*ChackSetVector*/
/*********************/
int CheckSetVector(Vector* _vector, int _max)
{
	int i, item;
	for(i = 0 ; i < _max ; ++i)
	{
		ASSERT_THAT(VectorGet(_vector, (size_t)i, &item) == ERR_OK);
		ASSERT_THAT(item == i * 7);
	}
	return PASS;
}
/*********************/
/*CheckDeleteVector*/
/*********************/
int CheckDeleteVector(Vector* _vector, int _max)
{
	int i, item;
	for(i = 0 ; i < _max ; ++ i)
	{
		ASSERT_THAT(VectorDelete(_vector, &item) == ERR_OK);
		ASSERT_THAT(item == (_max - 1 - i));
	}
	return PASS;
}
/*********************/
/*CheckItemsNumVector*/
/*********************/
int CheckItemsNumVector(Vector* _vector, int _max)
{
	int i, item;
	for(i=0 ; i < _max ; ++i)
	{
		ASSERT_THAT(VectorAdd(_vector, i) == ERR_OK);
		ASSERT_THAT(VectorItemsNum(_vector, (size_t*)&item) == ERR_OK);
		ASSERT_THAT(item == i+1);
	}
	for(i = 0 ; i < _max ; ++ i)
	{
		ASSERT_THAT(VectorDelete(_vector, &item) == ERR_OK);
		ASSERT_THAT(VectorItemsNum(_vector, (size_t*)&item) == ERR_OK);
		ASSERT_THAT(item == (_max - 1 - i));
	}
	return PASS;
}
/*****************************************************************/

/*********************/
/*VectorCreate*/
/*********************/

	/*create normal, input*/	
UNIT(vector_create_normal)
	Vector* _vector;
	_vector = VectorCreate(3, 4);
	ASSERT_THAT(_vector != NULL);
	VectorDestroy(_vector);	
END_UNIT
	
	/*create initial size is zero*/
UNIT(vector_create_initial_size_zero)
	Vector* _vector;
	_vector = VectorCreate(0, 4);
	ASSERT_THAT(_vector != NULL);
	VectorDestroy(_vector);	
END_UNIT	
	/*create block size is zero*/	
UNIT(vector_create_block_size_zero)
	Vector* _vector;
	_vector = VectorCreate(5, 0);
	ASSERT_THAT(_vector != NULL);
	VectorDestroy(_vector);	
END_UNIT	
	/*create initial and block size are zero*/	
UNIT(vector_create_initial_N_block_size_zero)
	Vector* _vector;
	ASSERT_THAT((_vector = VectorCreate(0, 0)) == NULL);
	VectorDestroy(_vector);	
END_UNIT	
/*********************/
/*VectorAdd*/
/*********************/	
	/*add null vector*/
UNIT(vector_add_null_vector)
	ASSERT_THAT(VectorAdd(NULL, 4) == ERR_NOT_INITIALIZED);	
END_UNIT	
	/*add normal*/
UNIT(vector_add_normal)
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT
	/*add initial size zero*/
UNIT(vector_add_initial_size_zero)
	Vector* _vector;
	_vector = VectorCreate(0, 4);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT
	/*add multiple items, realloc check*/
UNIT(vector_add_multiple_items)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	VectorAddFill(_vector, 128);
	VectorDestroy(_vector);	
END_UNIT
	/*add over flow- block size is zero*/
UNIT(vector_add_over_flow)
	Vector* _vector;
	_vector = VectorCreate(6, 0);
	VectorAddFill(_vector, 6);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OVERFLOW);
	VectorDestroy(_vector);	
END_UNIT	
	/*add after destroy*/
UNIT(vector_add_after_destroy)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_NOT_INITIALIZED);
END_UNIT
/*********************/
/*VectorGet*/
/*********************/
	/*get normal*/
UNIT(vector_get_normal)
	int item;
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OK);
	ASSERT_THAT(VectorGet(_vector, 0, &item) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT

	/*get NULL vector*/
UNIT(vector_get_null_vector)
	int item;
	ASSERT_THAT(VectorGet(NULL, 4, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*get NULL pointer*/
UNIT(vector_get_null_pointer)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorGet(_vector, 4, NULL) == ERR_NOT_INITIALIZED);
	VectorDestroy(_vector);	
END_UNIT
	/*get after destroy*/
UNIT(vector_get_after_destroy)
	int item;
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorGet(_vector, 4, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*get index equel to number of item*/
UNIT(vector_get_bad_index_equel_to_NOI)
	int item;
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorGet(_vector, 4, &item) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*get index higher then number of item*/
UNIT(vector_get_bad_index_higher_then_NOI)
	int item;
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorGet(_vector, 7, &item) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*get check values*/
UNIT(vector_get_check_values)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	VectorAddFill(_vector, 128);
	CheckAddVector(_vector, 128);
	VectorDestroy(_vector);	
END_UNIT
/*********************/
/*VectorSet*/
/*********************/

	/*set T1 | normal input*/
UNIT(vector_set_normal)
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OK);
	ASSERT_THAT(VectorSet(_vector, 0, 5) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT
	/*set T2 | NULL vector*/
UNIT(vector_set_null_vector)
	ASSERT_THAT(VectorSet(NULL, 4, 3) == ERR_NOT_INITIALIZED);
END_UNIT
	/*set T3 | set after destroy*/
UNIT(vector_set_after_destroy)
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorSet(_vector, 4, 8) == ERR_NOT_INITIALIZED);
END_UNIT
	/*set index equel to number of item*/
UNIT(vector_set_bad_index_equel_to_NOI)
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorSet(_vector, 6, 1) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*set index higher then number of item*/
UNIT(vector_set_bad_index_higher_then_NOI)
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorSet(_vector, 10, 1) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*set T5 | check vector*/
UNIT(vector_set_check_values)
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	VectorAddFill(_vector, 128);
	VectorSetFill(_vector, 128);
	CheckSetVector(_vector, 128);	
	VectorDestroy(_vector);	
END_UNIT


/*********************/
/*VectorDelete*/
/*********************/
	/*delete normal*/
UNIT(vector_delete_normal)
	int item;
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorAdd(_vector, 5) == ERR_OK);
	ASSERT_THAT(VectorDelete(_vector, &item) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT

	/*delete NULL vector*/
UNIT(vector_delete_null_vector)
	int item;
	ASSERT_THAT(VectorDelete(NULL, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*delete NULL pointer*/
UNIT(vector_delete_null_pointer)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorDelete(_vector, NULL) == ERR_NOT_INITIALIZED);
	VectorDestroy(_vector);	
END_UNIT
	/*delete delete after destroy*/
UNIT(vector_delete_after_destroy)
	int item;
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorDelete(_vector, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*delete underflow*/
UNIT(vector_delete_underflow)
	int item;
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorDelete(_vector, &item) == ERR_UNDERFLOW);
	VectorDestroy(_vector);	
END_UNIT
	/*delete multiple delete and check values*/
UNIT(vector_delete_multiple_delete_check_values)
	Vector* _vector;
	_vector = VectorCreate(2, 2);
	VectorAddFill(_vector, 128);
	CheckDeleteVector(_vector, 128);
	VectorDestroy(_vector);	
END_UNIT	
/*********************/
/*VectorItemNum*/
/*********************/
	/*itemNum normal*/
UNIT(vector_itemNum_normal)
	size_t item;
	Vector* _vector;
	_vector = VectorCreate(6, 4);
	VectorAddFill(_vector, 16);
	ASSERT_THAT(VectorItemsNum(_vector, &item) == ERR_OK);
	ASSERT_THAT(item == 16);
	VectorDestroy(_vector);	
END_UNIT

	/*itemNum NULL vector*/
UNIT(vector_itemNum_null_vector)
	size_t item;
	ASSERT_THAT(VectorItemsNum(NULL, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*itemNum NULL pointer*/
UNIT(vector_itemNum_null_pointer)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorItemsNum(_vector, NULL) == ERR_NOT_INITIALIZED);
	VectorDestroy(_vector);	
END_UNIT
	/*itemNum delete after destroy*/
UNIT(vector_itemNum_after_destroy)
	size_t item;
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorItemsNum(_vector, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	
	
	/*itemNum check value after add and delete*/
UNIT(vector_itemNum_check_values)
	Vector* _vector;
	_vector = VectorCreate(4, 4);
	CheckItemsNumVector(_vector, 128);
	VectorDestroy(_vector);	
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
	TEST(vector_itemNum_null_pointer)
	TEST(vector_itemNum_after_destroy)
	TEST(vector_itemNum_check_values)
END_SUITE

