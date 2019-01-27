#include <stdio.h>

    typedef struct
    {
    	char a;
    	char b;
    	char c;
    	char d;
    }sc;

    union Endian_u
    {
        int uInt;
        sc uChar;
    };
    

int main()
{
    union Endian_u endian_u;
    int endian = 0x12345678;

    endian_u.uInt = 0x12345678;

    if((char)endian == 0x12)
    {
        printf("big ,%x\n" ,endian);
    }
    else if((char)endian == 0x78)
    {
        printf("little,%x\n" ,endian);
        printf("%x\n" ,endian_u.uChar.a);
        printf("%x\n" ,endian_u.uChar.b);
        printf("%x\n" ,endian_u.uChar.c);
        printf("%x\n" ,endian_u.uChar.d);
    }

    if(endian_u.uChar.a == 0x12)
    {
        printf("big\n");
    }
    else if(endian_u.uChar.a == 0x78)
    {
        printf("little\n");
    }

    return 0;
}
