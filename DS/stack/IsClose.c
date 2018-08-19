#include "stack.h"
#include <string.h>
#include <stdio.h>
#include <stddef.h>
int IsClose( char* _string)
{
	Stack* stack;
	int i, a=0;
	size_t length = strlen(_string);
	stack = StackCreate(10, 3);
	for(i=0 ; i < length ; ++i)
	{
		if(_string[i] == '(' || _string[i] == '[' || _string[i] == '{')
		{
			StackPush(stack, _string[i]);
			continue;
		}
		switch(_string[i])
		{
			case ')':
				StackPop(stack, &a);
				if(a == '(')
				{
					StackPush(stack, _string[i]);
					continue;
				}
				return 0;
				break;
			case ']':
				StackPush(stack, &a);
				if(a == '[')
				{
					StackPush(stack, _string[i]);
					continue;
				}
				return 0;
				break;
			case '}':
				StackPop(stack, &a);
				if(a == '{')
				{
					StackPush(stack, _string[i]);
					continue;
				}
				return 0;
				break;
		}
	}
		return (StackIsEmpty(stack));
}

int main()
{
	char string[100];
	printf("please enter string\n");
	scanf("%c", string);
	if(IsClose(string))
	{
		printf("the parentheses are close.\n");
	}
	else
	{
		printf("the parentheses are close.\n");
	}
	return 0;
}
