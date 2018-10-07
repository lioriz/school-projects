#include "stack.h"
#include <stdlib.h>

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf
#define IS_INVALID(S) ((s) == NULL || (s)->m_magic != MAGIC)

struct Stack
{
    Vector* m_vector;
    size_t  m_magic;
};


/******************/
/*StackCreate*/
/******************/
Stack*  StackCreate( size_t _size, size_t _blockSize)
{
	Stack* stack;
	Vector* vec;
	
	stack = malloc(sizeof(Stack));
	if(!stack)
	{
		return NULL;
	}
	
	vec = VectorCreate(_size, _blockSize);
	if(!vec)
	{
		return NULL;
	}
	
	stack->m_vector = vec;
	stack->m_magic = MAGIC;
	
	return stack;
}
/******************/
/*StackDestroy*/
/******************/
void    StackDestroy(Stack** _stack)
{
	if(!IS_INVALID(&_stack))
	{
		VectorDestroy((*_stack)->m_vector);
		(*_stack)->m_magic = UNMAGIC;
		free(*_stack);
		*_stack = NULL;
	}
}
/******************/
/*StackPush*/
/******************/
ADTErr  StackPush(   Stack* _stack, void*  _item)
{
	if(!IS_INVALID(_stack))
	{
		
	}
	return Vector_Append(_stack->m_vector, _item); 
}
/******************/
/*StackPop*/
/******************/
ADTErr  StackPop(    Stack* _stack, void** _item)
{
	return Vector_Remove(_stack->m_vector, _item);
}
/******************/
/*StackTop*/
/******************/
ADTErr  StackTop(    Stack* _stack, void** _item)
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

