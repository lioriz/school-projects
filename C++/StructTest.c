#include <stdio.h>
#include <string.h>

typedef struct
{
    int i;
    char c[16];
}Src;

Src StructFunc(void)
{
    Src a;

    a.i = 8;

    strcpy(a.c, "lior");

    return a;
}

int main()
{
    Src a;

    a = StructFunc();

    printf("%d %s\n", a.i, a.c);

    return 0;
}