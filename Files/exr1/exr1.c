#include <stdio.h>
#include <ctype.h>

void countLet(FILE* fp)
{
	char arr[58] = {0};
	int i;
	while(!feof(fp))
	{
		i = fgetc(fp);
		if(isalpha(i))
		{
			++ arr[i-65];
		}
	}
	for(i = 0 ; i < 58 ; ++ i)
	{
		if(arr[i])
		{
			printf("%c    %d\n", i+65, arr[i]);
		}
	}
}



int main()
{
	FILE* fp = fopen("exr1.txt", "r");
	if(fp == NULL)
	{
		printf("no file\n");
	}
	else 
	{
		countLet(fp);
		fclose(fp);
	}
	return 0;
}
