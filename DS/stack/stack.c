#include "stack.h"
#include "vector.h"
#include <stdlib.h>
struct Stack
{
    Vector *m_vector;
};

struct Vector
{
    int*    m_items;          /**< The items */	
    size_t  m_originalSize;   /**< original allocated space for items */
    size_t  m_allocatedSize;  /**< actual allocated space for items	*/
    size_t  m_nItems; 	      /**< actual number of items */
    size_t  m_blockSize;	  /**< the chunk size to be allocated when no space*/
    size_t  m_magic;
};

/******************/
/*StackCreate*/
/******************/
Stack*  StackCreate( size_t _size, size_t _blockSize)
{
	Stack* stack_t = NULL;
	stack_t = malloc(sizeof(Stack));
	if( ! stack_t)
	{
		return NULL;
	}
	stack_t->m_vector = VectorCreate(_size, _blockSize);
	return stack_t;
}
/******************/
/*StackCreate*/
/******************/
void    StackDestroy(Stack* _stack)
{
	VectorDestroy(_stack->m_vector);
	free(_stack);
}
/******************/
/*StackPush*/
/******************/
ADTErr  StackPush(   Stack* _stack, int  _item)
{
	return VectorAdd(_stack->m_vector, _item); 
}
/******************/
/*StackPop*/
/******************/
ADTErr  StackPop(    Stack* _stack, int* _item)
{
	return VectorDelete(_stack->m_vector, _item);
}
/******************/
/*StackTop*/
/******************/
ADTErr  StackTop(    Stack* _stack, int* _item)
{
	if(_stack->m_vector->m_nItems==0)
	{
		return ERR_NOT_INITIALIZED;
	}
	return VectorGet(_stack->m_vector, _stack->m_vector->m_nItems-1, _item);
}
/******************/
/*StackIsEmpty*/
/******************/
int     StackIsEmpty(Stack* _stack)
{
	size_t num=0;
	VectorItemsNum(_stack->m_vector, &num);
	return ( num ) ? 0 : 1; /*one for empty*/
}
/******************/
/*StackPrint*/
/******************/
void    StackPrint(  Stack *_stack)
{
	VectorPrint(_stack->m_vector);
}

