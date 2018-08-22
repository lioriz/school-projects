#include <stdio.h>

void strCpy(char* _to, const char* _from)
{
	if(*_from == '\0')
	{
		*_to = *_from;
		return;
	}
	*_to = *_from;
	strCpy(_to + 1, _from + 1);
}

int main()
{
	char to[50], from[] = "hallo world";
	printf("%s\n", from);
	strCpy(to, from);
	printf("%s\n", to);
	return 0;
}

