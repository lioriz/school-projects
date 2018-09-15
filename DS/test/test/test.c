#include <stdio.h>

/*#include "TTY.h"*/

char* a[] = {"1 ", "2 ", "3 ", "4 "};

int main()
{
	int i;
	for(i = 0 ; i < 4 ; ++i)
	{
		printf("%s", a[i]);
		printf("\n");
	}	
	return 0;
}

