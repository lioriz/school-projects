#include "stack.h"
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

int PostFix(char* _input, char* _postFix)
{
	Stack* stack;
	int i, NOE = 0, value = 0;
	stack = StackCreate(10, 3);
	if(_input == NULL || _postFix == NULL )
	{
		return 0;
	}
	for(i = 0 ; _input[i] != '\0' ; ++i)
	{
		if(isdigit(_input[i]))
		{
			_postFix[NOE++] = _input[i];
		}
		else if(_input[i] == '-' || _input[i] == '+' || _input[i] == '*' || _input[i] == '/' || _input[i] == '^' || _input[i] == '%' || _input[i] == '(' || _input[i] == ')')
		{
			switch(_input[i])
			{
				case '-' :
				case '+' :
					if(value == 0 || value == '-' ||value == '+')
					{
						StackPush(stack, _input[i]);
						_postFix[NOE++] = ' ';
						break;
					} 
					StackTop(stack, &value);
					while(!StackIsEmpty(stack) && value != '(')
					{
						_postFix[NOE++] = ' ';
						StackPop(stack, &value);
						_postFix[NOE++] = (char)value;
						StackTop(stack, &value);
					}
					StackPush(stack, _input[i]);
					_postFix[NOE++] = ' ';
					break;
					
				case '*' :
				case '/' :
				case '%' :
					StackTop(stack, &value);
					if(value == 0 || value == '+' || value == '-' || value == '*' || value == '/' || value == '%')
					{
						StackPush(stack, _input[i]);
						_postFix[NOE++] = ' ';
						break;
					} 
					StackTop(stack, &value);
					while(!StackIsEmpty(stack) && value != '(')
					{
						_postFix[NOE++] = ' ';
						StackPop(stack, &value);
						_postFix[NOE++] = (char)value;
						StackTop(stack, &value);
					}
					StackPush(stack, _input[i]);
					_postFix[NOE++] = ' ';
					break;
					                 
				case '^' :
					StackTop(stack, &value);
					while(!StackIsEmpty(stack) && value != '(')
					{
						_postFix[NOE] = ' ';
						++NOE;
						StackPop(stack, &value);
						_postFix[NOE++] = (char)value;
						StackTop(stack, &value);
					}
						StackPush(stack, _input[i]);
						_postFix[NOE++] = ' ';
						break;
				case '(' :
					StackPush(stack, _input[i]);
					break;
				case ')' :
					StackTop(stack, &value);
					while(!StackIsEmpty(stack) && value != '(')
					{
						_postFix[NOE++] = ' ';
						StackPop(stack, &value);
						_postFix[NOE++] = (char)value;
						StackTop(stack, &value);
					}
					StackPop(stack, &value);
					value = 0;
					break;
			}
		}	
	}
	StackTop(stack, &value);		
	while(!StackIsEmpty(stack) && value != '(')
	{
		_postFix[NOE++] = ' ';
		StackPop(stack, &value);
		_postFix[NOE++] = (char)value;
	}
	_postFix[NOE] = '\0';
	free(stack);
	return 0;
}

int main()
{
	char arr[1000], prFix[1000]; 
	printf("enter string\n");
	scanf("%s", arr);
	PostFix(arr, prFix);
	printf("string is %s\n", prFix);
	return 0;
}
	
