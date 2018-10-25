#include <stdio.h>

int main()
{
    int i, count = 0;
    char num = 138;

    for(i = 0 ; i < 8 ; ++i)
    {
        if(num & 1)
        {
            ++count;
        }

        num >>= 1;
    }

    if(count == 1)
    {
        printf("pow 2\n");
    }
    else
    {
        printf("not pow 2\n");
    }

    return 0;
}