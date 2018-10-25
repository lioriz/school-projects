#include <stdio.h>

typedef struct
{
    size_t m_magic;
    char m_firstNode;
    size_t m_size;
    size_t m_OriginalSize;

}pool;


int main()
{
    printf("\n\n\n%ld\n\n\n", sizeof(pool));
    return 0;
}