#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */


#include <stdio.h>

#define STATUS(v) if((v == 0)){return 0;}else{printf("no zero\n");}

int main()
{
	STATUS(3);    
    printf("test3\n");
    
    STATUS(2);    
    printf("test2\n");
    
    STATUS(0);    
    printf("test0\n");
    
    STATUS(2);    
    printf("test2\n");
    
    STATUS(2);    
    printf("test2\n");

    return 0;
}
