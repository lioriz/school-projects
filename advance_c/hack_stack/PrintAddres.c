# include <stdio.h>
# include <stddef.h>

void foo(size_t a, size_t b, size_t c, size_t d, size_t e, size_t f, size_t g)
{
    printf("address %d, %x, value %lu\n", &a, &a, a);
    printf("address %d, %x, value %lu\n", &b, &b, b);
    printf("address %d, %x, value %lu\n", &c, &c, c);
    printf("address %d, %x, value %lu\n", &d, &d, d);
    printf("address %d, %x, value %lu\n", &e, &e, e);
    printf("address %d, %x, value %lu\n", &f, &f, f);
    printf("address %d, %x, value %lu\n", &g, &g, g);
    printf("address %d, %x, value %lu\n", ((&g) - 1), ((&g) - 1), *((&g) - 1));

}

int main()
{
    foo(1, 2, 3, 4, 5, 6, 7);

    return 0;
}