/**
 * when a string larger then 10 tabs is written, there is a stack smash because the return addres is destroyed
 * */


#include <stdio.h>
void foo()
{
    char something[10];
    
    printf("please enter a string\n");
    scanf("%s", something);
    printf("%s\n\n\n", something);
}

int main()
{
    int i = 0;
    while(i < 10)
    {
        ++i;
        foo();
    }

    return 0;
}