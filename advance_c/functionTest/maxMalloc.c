#include <stdlib.h>
#include <stdio.h>

#define aloc 3739000000

int main()
{
    int* a = malloc(aloc);

    if(a)
    {
        printf("\n\n\nsuccess %ld bite\n\n\n", aloc);
        free(a);
    }
    return 0;
}