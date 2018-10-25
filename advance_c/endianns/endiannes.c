#include <stdio.h>\

    union Endian_u
    {
        int uInt;
        char uChar;
    };

int main()
{
    union Endian_u endian_u;
    int endian = 0x12345678;

    endian_u.uInt = 0x12345678;

    if((char)endian == 0x12)
    {
        printf("big\n");
    }
    else if((char)endian == 0x78)
    {
        printf("little\n");
    }

    if(endian_u.uChar == 0x12)
    {
        printf("big\n");
    }
    else if(endian_u.uChar == 0x78)
    {
        printf("little\n");
    }

    return 0;
}
