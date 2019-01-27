#include <unistd.h>

int main()
{
	if(fork() == 0)
	{
		while(1)
		{
		}
	}
	
	sleep(10);
	
	return 0;
}
