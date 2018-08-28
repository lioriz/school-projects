#include <stdio.h>
#include "bit.h"

int main()
{
	unsigned int NOF, bn, i=0;
	BitMap* bm;
	Bit bitFunc[3] = {
						BitOn,
						BitOff,
						IsBitOn
					};
	printf("please enter the NOF.\n");
	scanf("%u", &NOF);
	bm = BitMapCreate(NOF);
	if(bm == NULL)
	{
		return 1;
	}
	while(i != 3)
	{
		printf("to turn bit on press 0 and bn.\n");
		printf("to turn bit off press 1 and bn.\n");
		printf("to check if bit on press 2 and bn.\n");
		printf("to exit press 3 and bn.\n");
		scanf("%u%u", &i, &bn);
		if(i != 0 && i != 1 && i != 2)
		{
			continue;
		}
		i = bitFunc[i](bm, bn);
		if(i == 1)
		{
			printf("the action succeed.\n");	
		}
	}
	BitMapDestroy(bm);
	return 0;
}
