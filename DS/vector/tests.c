#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

struct Vector
{
    int*    m_items;          /**< The items */	
    size_t  m_originalSize;   /**< original allocated space for items */
    size_t  m_allocatedSize;  /**< actual allocated space for items	*/
    size_t  m_nItems; 	      /**< actual number of items */
    size_t  m_blockSize;	  /**< the chunk size to be allocated when no space*/
    size_t  m_magic;
};



/**********************/
/*********main*********/
/**********************/
int main()
{
	Vector* vector=NULL;
	ADTErr status;
	int i, item, arr[100];
	int* itemNull=NULL;
/*********************/
/*VectorCreate*/
/*********************/
	/*create T1 | norma, input*/	
	vector=VectorCreate(3, 4);
	if(vector==NULL)
	{
		printf("problem with create T1\n");
		SmallPrint(vector);
	}
	else
	{
		printf("create T1 OK\n");
		SmallPrint(vector);
	}
	VectorDestroy(vector);
	/*create T2 | initial size is zero*/	
	vector=VectorCreate(0, 4);
	if(vector==NULL)
	{
		printf("problem with create T2\n");
		SmallPrint(vector);
	}
	else
	{
		printf("create T2 OK\n");
		SmallPrint(vector);
	}
	VectorDestroy(vector);
	/*create T3 | block size is zero*/	
	vector=VectorCreate(3, 0);
	if(vector==NULL)
	{
		printf("problem with create T3\n");
		SmallPrint(vector);
	}
	else
	{
		printf("create T3 OK\n");
		SmallPrint(vector);
	}
	VectorDestroy(vector);
	/*create T4 | initial and block size is zero*/	
	vector=VectorCreate(0, 0);
	if(vector==NULL)
	{
		printf("create T3 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with create T3\n");
		SmallPrint(vector);
	}
	VectorDestroy(vector);
/*********************/
/*VectorAdd*/
/*********************/
	vector=VectorCreate(3, 3);
	/*add T1 | normal input*/
	status = VectorAdd(vector, 4);
	if(status!=ERR_OK)
	{
		printf("add T1 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with add T1\n");
		SmallPrint(vector);
	}
	/*add T2 | NULL vector*/
	VectorDestroy(vector);
	vector=NULL;
	status = VectorAdd(vector, 4);
	if(status==ERR_NOT_INITIALIZED)
	{
		printf("add T2 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with add T2\n");
		SmallPrint(vector);
	}
	/*add T3 | over flow (block size is zero)*/
	vector=VectorCreate(1, 0);
	status = VectorAdd(vector, 4);
	status = VectorAdd(vector, 3);
	status = VectorAdd(vector, 3);
	if(status==ERR_OVERFLOW)
	{
		printf("add T3 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with add T3\n");
		SmallPrint(vector);
	}
	/*add T4 | add after destroy*/
	VectorDestroy(vector);
	status = VectorAdd(vector, 3);
	if(status==ERR_NOT_INITIALIZED)
	{
		printf("add T4 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with add T4\n");
		SmallPrint(vector);
	}
	/*add T5 | multiple realloc*//*TODO add chackvector*/
	vector=VectorCreate(4, 2);
	for(i=0 ; i < 40 ; ++i)
	{
		status = VectorAdd(vector, i);
		if(status==ERR_REALLOCATION_FAILED)
		{	
			printf("add T5 reallocation broblem, item=%d.\n", i);
			SmallPrint(vector);
		}
		else if(status==!ERR_OK)
		{
			printf("problem with add T5, item=%d.\n", i);
			SmallPrint(vector);
		}
		else
		{
			printf("add T5 ok, item=%d.\n", i);
			SmallPrint(vector);
		}
	}
	/*add T6 | initial size zero*/
	VectorDestroy(vector);
	vector=VectorCreate(0, 2);
	status = VectorAdd(vector, 5);
	status = VectorAdd(vector, i);
	if(status==!ERR_OK)
	{
		printf("problem with add T6.\n");
		SmallPrint(vector);
	}
	else
	{
		printf("add T6 ok.\n");
		SmallPrint(vector);
	}
/*********************/
/*VectorGet*/
/*********************/
	/*get T1 | normal input*/
	VectorDestroy(vector);
	vector=VectorCreate(3, 3);
	status=VectorGet(vector, 0, &item);
	if(status==!ERR_OK)
	{
		printf("problem with get T1 value is %d.\n", item);
		SmallPrint(vector);
	}
	else
	{
		printf("get T1 ok, item is %d.\n", item);
		SmallPrint(vector);
	}
	/*get T2 | NULL vector, item*/
	/*get T2.1 | NULL vector*/
	VectorDestroy(vector);
	vector=NULL;
	status = VectorGet(vector, 4, &item);
	if(status ==  ERR_NOT_INITIALIZED)
	{
		printf("get T2 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with get T2\n");
		SmallPrint(vector);
	}
	/*get T2.2 | NULL *item*/
	vector=VectorCreate(3, 3);
	status = VectorGet(vector, 4, itemNull);
	if(status==ERR_NOT_INITIALIZED)
	{
		printf("get T2 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with get T2\n");
		SmallPrint(vector);
	}
	/*get T3 | get after destroy*/
	VectorDestroy(vector);
	status = VectorGet(vector, 2, &item);
	if(status==ERR_NOT_INITIALIZED)
	{
		printf("get T3 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with get T3\n");
		SmallPrint(vector);
	}
	/*get T4 | bad index*/
	vector=VectorCreate(3, 3);
	VectorFill(vector, 10);
	/*get T4.1 | index equel to number of item*/
	status = VectorGet(vector, vector->m_nItems, &item);
	if(status==ERR_WRONG_INDEX)
	{
		printf("get T4.1 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with get T4.1\n");
		SmallPrint(vector);
	}
	/*get T4.2 | index higher then number of item*/
	status = VectorGet(vector, vector->m_nItems+4, &item);
	if(status==ERR_WRONG_INDEX)
	{
		printf("get T4.2 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with get T4.2\n");
		SmallPrint(vector);
	}
	/*get T5 | check vector*/
	VectorDestroy(vector);
	vector=VectorCreate(3, 3);
	VectorFill(vector, 10);
	for(i=0 ; i<0 ; ++i)
	{
		VectorGet(vector, i, arr[i]);
	}
	if(!CheckVector(vector, arr))
	{
		printf("get T5 OK\n");
		SmallPrint(vector);
	}
	else
	{
		printf("problem with get T5\n");
		SmallPrint(vector);
	}
	
	
	
	
return 0;
}
