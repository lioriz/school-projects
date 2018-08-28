#include "vector.h"
#define LENGT(arr) (sizeof(arr) / sizeof(arr[0]))
#include "mu_test.h"
#include 

/*********************/
/*ChackVector*/
/*********************/
int CheckVector(Vector* _vector, int* _ref)
{
	int i;
	for(i = 0 ; i < _vector->m_nItems ; ++i)
	{
		if(_vector->m_items[i] != _ref[i])
		{
			return 1;
		}
	}
		return 0;
}
/*********************/
/*SmallPrint*/
/*********************/
void   SmallPrint(const Vector* _vector)
{
	if(!_vector)
	{
		printf("ERR NOT INITIALIZED.\n");
		return;
	}
	printf("The number of items is %lu, the original size is %lu, the curent size is %lu, the block size is %lu.\n", _vector->m_nItems, _vector->m_originalSize, _vector->m_allocatedSize, _vector->m_blockSize);
}

/*********************/
/*VectorFill*/
/*********************/
void VectorFill(Vector* _vector, int max)
{
	int i;
	for(i=0 ; i < max ; ++i)
	{
		VectorAdd(_vector, i);
	}
}

UNIT(queue_create_normal)
	
	Queue* queue = NULL;
		
END_UNIT

/*********************/
/*VectorCreate*/
/*********************/
void TestCreate(Vector* _vector)
{
	/*create T1 | normal, input*/	
	_vector=VectorCreate(3, 4);
	if(_vector == NULL)
	{
		printf("problem with create vector with normal input.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("create vector with normal input is ok\n");
		SmallPrint(_vector);
	}
	/*create T2 | initial size is zero*/	
	VectorDestroy(_vector);
	_vector = VectorCreate(0, 4);
	if(_vector == NULL)
	{
		printf("problem with create vector when initial size is zero\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("create vector when initial size is zero is ok.\n");
		SmallPrint(_vector);
	}
	/*create T3 | block size is zero*/	
	VectorDestroy(_vector);
	_vector = VectorCreate(3, 0);
	if(_vector == NULL)
	{
		printf("problem with create vector when block size is zero.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("create vector when block size is zero is ok.\n");
		SmallPrint(_vector);
	}
	/*create T4 | initial and block size are zero*/	
	VectorDestroy(_vector);
	_vector = VectorCreate(0, 0);
	if(_vector == NULL)
	{
		printf("create vector when initial size & block size are zero is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem with create vector when initial size & block size are zero.\n");
		SmallPrint(_vector);
	}
}
/*********************/
/*VectorAdd*/
/*********************/
void TestAdd(Vector* _vector)
{
	ADTErr status;
	int i, arr[100] = {0};
	/*add T1 | NULL vector*/
	_vector = NULL;
	status = VectorAdd(_vector, 4);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("add item with NUll vector is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem add item with NUll vector\n");
		SmallPrint(_vector);
	}
	/*add T2 | over flow (block size is zero)*/
	_vector = VectorCreate(1, 0);
	status = VectorAdd(_vector, 4);
	status = VectorAdd(_vector, 3);
	status = VectorAdd(_vector, 3);
	if(status == ERR_OVERFLOW)
	{
		printf("add item when block size is zero is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem add item when block size is zero is ok\n");
		SmallPrint(_vector);
	}
	/*add T3 | add after destroy*/
	VectorDestroy(_vector);
	status = VectorAdd(_vector, 3);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("add item after destroy vector is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem add item after destroy vector is ok\n");
		SmallPrint(_vector);
	}
	/*add T4, T5| multiple realloc, multipple value*/
	/*add T5 | multiple realloc*/
	_vector=VectorCreate(2, 2);
	for(i=0 ; i < 10 ; ++i)
	{
		arr[i] = i;
		status = VectorAdd(_vector, i);
		if(status == ERR_REALLOCATION_FAILED)
		{	
			printf("reallocation broblem, item=%d.\n", i);
			SmallPrint(_vector);
		}
		else if(status != ERR_OK)
		{
			printf("problem multiple adding, item=%d.\n", i);
			SmallPrint(_vector);
		}
		else
		{
			printf("multiple adding is ok, item=%d.\n", i);
			SmallPrint(_vector);
		}
	}
	/*add T5| multipple value*/
	if(! CheckVector(_vector, arr))
	{
		printf("adding normal values is ok.\n");
		SmallPrint(_vector);
	}
	else 
	{
		printf("problem adding normal values.\n");
		SmallPrint(_vector);
	}
	
	
	/*add T6 | initial size zero*/
	VectorDestroy(_vector);
	_vector = VectorCreate(0, 2);
	status = VectorAdd(_vector, 5);
	status = VectorAdd(_vector, 3);
	if(status != ERR_OK)
	{
		printf("problem add item when initial size is zero.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("add item when initial size is zero is ok.\n");
		SmallPrint(_vector);
	}
}
/*********************/
/*VectorGet*/
/*********************/
void TestGet(Vector* _vector)
{
	ADTErr status;
	int item, arr[100];
	int* itemNull = NULL;
	size_t index;
	/*get T1 | NULL vector, item*/
	/*get T1.1 | NULL vector*/
	VectorDestroy(_vector);
	_vector=NULL;
	status = VectorGet(_vector, 4, &item);
	if(status ==  ERR_NOT_INITIALIZED)
	{
		printf("get item with NULL vector is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem get item with NULL vector\n");
		SmallPrint(_vector);
	}
	/*get T1.2 | NULL *item*/
	_vector = VectorCreate(3, 3);
	status = VectorGet(_vector, 4, itemNull);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("get item witv NULL pointer is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem get item witv NULL pointer\n");
		SmallPrint(_vector);
	}
	/*get T2 | get after destroy*/
	VectorDestroy(_vector);
	status = VectorGet(_vector, 2, &item);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("get item after vector destroy is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem get item after vector destroy\n");
		SmallPrint(_vector);
	}
	/*get T3 | bad index*/
	_vector = VectorCreate(3, 3);
	VectorFill(_vector, 10);
	/*get T3.1 | index equel to number of item*/
	status = VectorGet(_vector, _vector->m_nItems, &item);
	if(status == ERR_WRONG_INDEX)
	{
		printf("get item when index is equel to number of item is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem get item when index is equel to number of item\n");
		SmallPrint(_vector);
	}
	/*get T3.2 | index higher then number of item*/
	status = VectorGet(_vector, _vector->m_nItems + 4, &item);
	if(status == ERR_WRONG_INDEX)
	{
		printf("get item when index is higher then number of item is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem get item when index is higher then number of item\n");
		SmallPrint(_vector);
	}
	/*get T4 | check vector(normal values)*/
	for(index=0 ; index<10 ; ++index)
	{
		VectorGet(_vector, index, &arr[index]);
	}
	if(!CheckVector(_vector, arr))
	{
		printf("get multiples items is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem get multiples items\n");
		SmallPrint(_vector);
	}
}
/*********************/
/*VectorSet*/
/*********************/
void TestSet(Vector* _vector)
{
	ADTErr status;
	int arr[100];
	size_t index;
	/*set T1 | normal input*/
	VectorDestroy(_vector);
	_vector=VectorCreate(3, 3);
	status = VectorSet(_vector, 0, 2);
	if(status == ERR_OK && _vector->m_items[0] == 2)
	{
		printf("set item with good index is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem set item with good index.\n");
		SmallPrint(_vector);
	}
	/*set T2 | NULL vector*/
	VectorDestroy(_vector);
	_vector = NULL;
	VectorSet(_vector, 0, 2);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("set item witv NULL vector is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem set item witv NULL vector.\n");
		SmallPrint(_vector);
	}
	/*set T3 | set after destroy*/
	VectorDestroy(_vector);
	VectorSet(_vector, 0, 2);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("set item after destroy is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem set item after destroy.\n");
		SmallPrint(_vector);
	}
	/*set T4 | bad index*/
	_vector = VectorCreate(3, 3);
	VectorFill(_vector, 10);
	/*set T4.1 | index equel to number of item*/
	status = VectorSet(_vector, _vector->m_nItems, 4);
	if(status == ERR_WRONG_INDEX)
	{
		printf("set item when index is equel to number of item is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem set item when index is equel to number of item\n");
		SmallPrint(_vector);
	}
	/*set T4.2 | index higher then number of item*/
	status = VectorSet(_vector, _vector->m_nItems + 4, 3);
	if(status == ERR_WRONG_INDEX)
	{
		printf("set item when index is higher then number of item is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem set item when index is higher then number of item\n");
		SmallPrint(_vector);
	}
	/*set T5 | check vector*/
	VectorDestroy(_vector);
	_vector = VectorCreate(3, 2);
	VectorFill(_vector, 10);
	for(index=0 ; index<10 ; ++index)
	{
		arr[index]=(int)index * 3;
		status=VectorSet(_vector, index, arr[index]);
	}
	
	if(!CheckVector(_vector, arr))
	{
		printf("set item witv multiple items is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem set item witv multiple items.\n");
		SmallPrint(_vector);
	}
}
/*********************/
/*VectorDelete*/
/*********************/
void TestDelete(Vector* _vector)
{
	ADTErr status;
	int i, item, arr[100];
	int* itemNull = NULL;
	/*delete T1 | NULL vector, item*/
	/*delete T1.1 | NULL vector*/
	VectorDestroy(_vector);
	_vector = NULL;
	status = VectorDelete(_vector, &item);
	if(status ==  ERR_NOT_INITIALIZED)
	{
		printf("delete item witv NULL vector is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem delete item witv NULL vector\n");
		SmallPrint(_vector);
	}
	/*delete T1.2 | NULL *item*/
	_vector=VectorCreate(3, 3);
	status = VectorDelete(_vector, itemNull);
	if(status==ERR_NOT_INITIALIZED)
	{
		printf("delete item witv NULL pointer is ok\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem delete item witv NULL pointer\n");
		SmallPrint(_vector);
	}
	/*delete T2 | delete after destroy*/
	VectorDestroy(_vector);
	VectorDelete(_vector, &item);
	if(status == ERR_NOT_INITIALIZED)
	{
		printf("delete itam after destroy is ok.\n");
		SmallPrint(_vector);
	}
	else
	{
		printf("problem delete itam after destroy.\n");
		SmallPrint(_vector);
	}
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
	VectorFill(_vector, 10);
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
	VectorFill(_vector, 10);
	if(!CheckVector(_vector, arr))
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
	VectorFill(_vector, 10);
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
	
	TEST(queue_create_normal)

END_SUITE

