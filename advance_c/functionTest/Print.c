#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */


#include <stdio.h>
#include <time.h>

int main()
{
    double test = 1234.5678;
    struct timespec nano; 

    nano.tv_sec = test;
    nano.tv_nsec = (test - nano.tv_sec) * 1000000000;

    printf("%f, %ld, %ld\n", test*1000000000, nano.tv_sec, nano.tv_nsec);

    return 0;
}