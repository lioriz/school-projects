#include "stack.h"
#include <string.h>
#include <stdio.h>

int IsClose( char* _string)
{
	Stack* stack;
	char a=0;
	stack = StackCreate(10, 3);
	int i, length = strlen(_string);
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
				StackTop(stack, &a);
				if(a == '(')
				{
					StackPush(stack, _string[i]);
					continue;
				}
				return 0;
				break;
			case ']':
				StackTop(stack, &a);
				if(a == '[')
				{
					StackPush(stack, _string[i]);
					continue;
				}
				return 0;
				break;
			case '}':
				StackTop(stack, &a);
				if(a == '{')
				{
					StackPush(stack, _string[i]);
					continue;
				}
				return 0;
				break;
		}
		return ! StackIsEmpty(stack);
	}
}

int main()
{
	char string[100];
	printf("please enter string\n");
	scanf("%c", arr);
	if(IsClose(arr))
	{
		printf("the parentheses are close.\n");
	}
	else
	{
		printf("the parentheses are close.\n");
	}
	return 0;
}
