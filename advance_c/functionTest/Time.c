#include <unistd.h>
#include <time.h>
#include <stdio.h>







int main()
{
    struct timespec nano;
    int i;
	


    for(i = 0 ; i < 5 ; ++i)
    {
	    
        clock_gettime(CLOCK_REALTIME, &nano);
        
        printf(" %ld\n", nano.tv_nsec);
        
        fflush(stdout);
		sleep(1);

    }

    return 0;
}




