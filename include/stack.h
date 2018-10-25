#ifndef __STACK_H__
#define __STACK_H__ 
#include "vector.h"

typedef struct Stack Stack;

typedef enum 
{
	
}Stack_Stat;


Stack*  StackCreate( size_t _size, size_t _blockSize);
void    StackDestroy(Stack** _stack, void (*_elementDestroy)(void* _item));
Stack_Stat  StackPush(   Stack* _stack, void*  _item);
Stack_Stat  StackPop(    Stack* _stack, void** _item);
Stack_Stat  StackTop(    Stack* _stack, void** _item);
int     StackIsEmpty(Stack* _stack);

#endif /*__STACK_H__*/
