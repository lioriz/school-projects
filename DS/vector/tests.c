#include "vector.h"
#define LENGT(arr) (sizeof(arr) / sizeof(arr[0]))
#include "mu_test.h"
#include 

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
		ASSERT_THAT(VectorGet(_vector, i, &item) == ERR_OK);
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
		ASSERT_THAT(VectorSet(_vector, i, i * 7) == ERR_OK);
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
		ASSERT_THAT(VectorGet(_vector, i, &item) == ERR_OK);
		ASSERT_THAT(item == i * 7);
	}
	return PASS;
}

/*****************************************************************/

/*********************/
/*VectorCreate*/
/*********************/

	/*create normal, input*/	
UNIT(vector_create_normal)
	Vector = _vector;
	ASSERT_THAT((_vector = VectorCreate(3, 4)) != NULL);
	VectorDestroy(_vector);	
END_UNIT
	
	/*create initial size is zero*/
UNIT(vector_create_initial_size_zero)
	Vector = _vector;
	ASSERT_THAT((_vector = VectorCreate(0, 4)) != NULL);
	VectorDestroy(_vector);	
END_UNIT	
	/*create block size is zero*/	
UNIT(vector_create_block_size_zero)
	Vector = _vector;
	ASSERT_THAT((_vector = VectorCreate(5, 0)) != NULL);
	VectorDestroy(_vector);	
END_UNIT	
	/*create initial and block size are zero*/	
UNIT(vector_create_initial_N_block_size_zero)
	Vector = _vector;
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
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT
	/*add initial size zero*/
UNIT(vector_add_initial_size_zero)
	Vector = _vector;
	_vector = VectorCreate(0, 4);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT
	/*add multiple items, realloc check*/
UNIT(vector_add_over_flow)
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	VectorAddFill(_vector, 128);
	VectorDestroy(_vector);	
END_UNIT
	/*add over flow- block size is zero*/
UNIT(vector_add_over_flow)
	Vector = _vector;
	_vector = VectorCreate(6, 0);
	VectorAddFill(_vector, 6);
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_OVERFLOW);
	VectorDestroy(_vector);	
END_UNIT	
	/*add after destroy*/
UNIT(vector_add_after_destroy)
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorAdd(_vector, 4) == ERR_NOT_INITIALIZED);
END_UNIT
/*********************/
/*VectorGet*/
/*********************/
	/*get normal*/
UNIT(vector_get_normal)
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorGet(_vector, 4, &item) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT

	/*get NULL vector*/
UNIT(vector_get_null_vector)
	int item;
	ASSERT_THAT(VectorGet(NULL, 4, &item); == ERR_NOT_INITIALIZED);
END_UNIT
	/*get NULL pointer*/
UNIT(vector_get_null_pointer)
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorGet(_vector, 4, NULL); == ERR_NOT_INITIALIZED);
	VectorDestroy(_vector);	
END_UNIT
	/*get after destroy*/
UNIT(vector_get_after_destroy)
	int item;
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorGet(_vector, 4, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*get index equel to number of item*/
UNIT(vector_get_bad_index(equel_to_NOI))
	int item;
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorGet(_vector, 4, &item) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*get index higher then number of item*/
UNIT(vector_get_bad_index(higher_then_NOI))
	int item;
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorGet(_vector, 7, &item) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*get check values*/
UNIT(vector_get_check_values)
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	VectorAddFill(_vector, 64);
	CheckAddVector(_vector, 64);
	VectorDestroy(_vector);	
END_UNIT
/*********************/
/*VectorSet*/
/*********************/

	/*set T1 | normal input*/
UNIT(vector_set_normal)
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorSet(_vector, 4, 5) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT
	/*set T2 | NULL vector*/
UNIT(vector_set_null_vector)
	ASSERT_THAT(VectorSet(NULL, 4, 3) == ERR_NOT_INITIALIZED);
END_UNIT
	/*set T3 | set after destroy*/
UNIT(vector_set_after_destroy)
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorSet(_vector, 4, 8) == ERR_NOT_INITIALIZED);
END_UNIT
	/*set index equel to number of item*/
UNIT(vector_set_bad_index(equel_to_NOI))
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorSet(_vector, 6, 1) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*set index higher then number of item*/
UNIT(vector_set_bad_index(higher_then_NOI))
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorSet(_vector, 10, 1) == ERR_WRONG_INDEX);
	VectorDestroy(_vector);	
END_UNIT
	/*set T5 | check vector*/
UNIT(vector_set_check_values)
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	
	VectorDestroy(_vector);	
END_UNIT
VectorAddFill(_vector, 50)
VectorSetFill(_vector, 50)
CheckSetVector(_vector, 50)


/*********************/
/*VectorDelete*/
/*********************/

	/*delete normal*/
UNIT(vector_delete_normal)
	int item;
	Vector = _vector;
	_vector = VectorCreate(6, 4);
	ASSERT_THAT(VectorDelete(_vector, 4, &item) == ERR_OK);
	VectorDestroy(_vector);	
END_UNIT

	/*delete NULL vector*/
UNIT(vector_delete_null_vector)
	int item;
	ASSERT_THAT(VectorDelete(NULL, 4, &item) == ERR_NOT_INITIALIZED);
END_UNIT
	/*delete NULL pointer*/
UNIT(vector_delete_null_pointer)
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	ASSERT_THAT(VectorDelete(_vector, 4, NULL) == ERR_NOT_INITIALIZED);
	VectorDestroy(_vector);	
END_UNIT
	/*delete T2 | delete after destroy*/
UNIT(vector_get_null_pointer)
	int item;
	Vector = _vector;
	_vector = VectorCreate(4, 4);
	VectorDestroy(_vector);	
	ASSERT_THAT(VectorDelete(_vector, 4, &item) == ERR_NOT_INITIALIZED);
END_UNIT



/*TODO from here*/




	/*delete T3 | underflow*/
	_vector=VectorCreate(3, 3);
	VectorDelete(_vector, &item);
	if(status == ERR_UNDERFLOW)
	{
		printf("delete underflow is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem delete underflow.\n");
		SmallPrint(_vector);
	}
	/*delete T4 T5 T6*/
	VectorAddFill(_vector, 10);
	for(i=0 ; i<10 ; ++i)
	{
		status = VectorDelete(_vector, &item);
		arr[9-i]=item;
	}
	/*delete T4 | nItem check*/
	status = VectorDelete(_vector, &item);
	if(_vector->m_nItems == 0 || status == ERR_OK)
	{
		printf("delete item nItem is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem delete item nItem.\n");
		SmallPrint(_vector);
	}
	/*delete T5 | realloc/multiple delete*/
	if(status != ERR_OK)
	{
		printf("problem with multiple delete.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("multiple delete is ok.\n");
		SmallPrint(_vector);
	}
	/*delete T6 | check vector*/
	VectorAddFill(_vector, 10);
	if(!CheckAddVector(_vector, arr))
	{
		printf("delete values are ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem with delete values.\n");
		SmallPrint(_vector);
	}
} 
/*********************/
/*VectorItemNum*/
/*********************/
void TestItemNum(Vector* _vector)
{
	ADTErr status;
	size_t itemNum;
	size_t* itemNumNULL = NULL;
	/*itemNum T1 | NULL vector, *numOfItems*/
	/*itemNum T1.1 | NULL vector*/
	VectorDestroy(_vector);
	_vector = NULL;
	status = VectorItemsNum(_vector, &itemNum);
	if(status ==  ERR_NOT_INITIALIZED)
	{
		printf("itemNum with NULL vector is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem itemNum with NULL vector\n");
		SmallPrint(_vector);
	}
	/*itemNum T1.2 | NULL *numOfItems*/
	_vector = VectorCreate(3, 3);
	status = VectorItemsNum(_vector, itemNumNULL);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("itemNum witv NULL pointer is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem itemNum witv NULL pointer\n");
		SmallPrint(_vector);
	}
	/*itemNum T2 | check value*/
	VectorAddFill(_vector, 10);
	status = VectorItemsNum(_vector, &itemNum);
	if(status == ERR_OK || itemNum == 10)
	{
		printf("itemNum value is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem with itemNum T2\n");
		SmallPrint(_vector);
	}
	/*itemNum T3 | delete after destroy*/
	VectorDestroy(_vector);
	VectorItemsNum(_vector, &itemNum);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("itemNum after destroy is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem itemNum after destroy.\n");
		SmallPrint(_vector);
	}
}

TEST_SUITE(framework test)
	
	

END_SUITE

