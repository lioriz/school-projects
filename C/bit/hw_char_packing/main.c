#include <stdio.h>
#include "charPacking.h"

int main()
{
	int len;
	char str[128];
	printf("please enter string\n");
	scanf("%s", str);
	len = pack(str);
	BitPrint(str, len);
	return 0;
}
