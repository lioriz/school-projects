#include <stdio.h>

void hanoi(int _n, char _from, char _to, char _via)
{
	if(_n == 1)
	{
		printf("move disk %d from %c to %c.\n", _n, _from, _to);
		return;
	}
	hanoi(_n-1, _from, _via, _to);
	printf("move disk %d from %c to %c.\n", _n, _from, _to);
	hanoi(_n-1, _via, _to, _from); 
	return;
}

int main()
{
	hanoi(10, 'A', 'B', 'C');
	return 0;
}


