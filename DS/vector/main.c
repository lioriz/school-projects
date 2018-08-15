#include "vector.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


int main()
{
	size_t  _initialSize=6, _extensionBblockSize=2, _index=4, _numOfItems=7;
	int _item=4;
	Vector* _vector;
	ADTErr status;
	
	
	_vector=VectorCreate( _initialSize, _extensionBblockSize);
	/*check the insert*/
	
 	for(_item=0 ; _item<50 ; _item++)
 	{
		status=VectorAdd(_vector, _item);
	}
	
	VectorPrint(_vector);
	
	/*check the delte*/
	
	for(_item=0 ; _item<55 ; _item++)
 	{
		status=VectorDelete(_vector, &_item);
		if(status==ERR_NOT_INITIALIZED)
		{
			printf("i=%d ERR_NOT_INITIALIZED\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_UNDERFLOW)
		{
			printf("i=%d ERR_UNDERFLOW\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_REALLOCATION_FAILED)
		{
			printf("i=%d ERR_REALLOCATION_FAILED\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_OK)
		{
			printf("i=%d ERR_OK\n", _item);
			SmallPrint(_vector);
		}
	}
	
	VectorPrint(_vector);
	
	/*check VectorGet with number of item =0*/
	
	status=VectorGet(_vector, _index, &_item);
	if(status==ERR_NOT_INITIALIZED)
	{
		printf("_item=%d ERR_NOT_INITIALIZED\n", _item);
		SmallPrint(_vector);
	}
	else if(status==ERR_OVERFLOW)
	{
		printf("_item=%d ERR_OVERFLOW\n", _item);
		SmallPrint(_vector);
	}
	else if(status==ERR_OK)
	{
		printf("_item=%d ERR_OK\n", _item);
		SmallPrint(_vector);
	}
	
	/*check VectorGet*/
	
	for(_item=0 ; _item<50 ; _item++)
 	{
		status=VectorAdd(_vector, _item);
	}
	
	for(_index=0 ; _index<60 ; _index++)
	{
		status=VectorGet(_vector, _index, &_item);
		if(status==ERR_NOT_INITIALIZED)
		{
			printf("_item=%d ERR_NOT_INITIALIZED\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_OVERFLOW)
		{
			printf("_item=%d ERR_OVERFLOW\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_OK)
		{
			printf("_item=%d ERR_OK\n", _item);
			SmallPrint(_vector);
		}
		
		
	}
	
	/*check VectorSet*/
	
	for(_item=0 ; _item<50 ; _item++)
 	{
		status=VectorSet(_vector, 68-_item,  _item);
		if(status==ERR_NOT_INITIALIZED)
		{
			printf("_item=%d ERR_NOT_INITIALIZED\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_OVERFLOW)
		{
			printf("_item=%d ERR_OVERFLOW\n", _item);
			SmallPrint(_vector);
		}
		else if(status==ERR_OK)
		{
			printf("_item=%d ERR_OK\n", _item);
			SmallPrint(_vector);
		}
		
	}
	
	status=VectorItemsNum(_vector, &_numOfItems);
	
	
	VectorDestroy(_vector);
	
		
	return 0;

}
