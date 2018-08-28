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
	printf("please enter string\n");
	scanf("%s", str);
	len = packStruct(str);
	BitPrint(str, len);
	/*BitPrintChar(4);
	BitPrintChar(7);
	BitPrintChar(BitsAdd(4, 7));*/
	
	return 0;
}
