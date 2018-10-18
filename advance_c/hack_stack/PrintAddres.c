#include <stdio.h>
#include <string.h>

/*0x7fffffffdb88*/


void foo1 (size_t arg1, size_t arg2, size_t arg3, size_t arg4, size_t arg5, size_t arg6, size_t arg7, size_t arg8);

void foo2()
{
	printf("hack\n\n\n");
}


int main()
{
	
	foo1(1, 2, 3, 4, 5, 6, 7, 8);	
	printf("\n");
	
	return 0;
}


void foo1 (size_t arg1, size_t arg2, size_t arg3, size_t arg4, size_t arg5, size_t arg6, size_t arg7, size_t arg8)
{
	size_t* ptr = &arg8;
	
	printf("main\t%p\n\n", main);	
	
	*(ptr + 2) = foo2;

	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);
	--ptr;
	printf("Address %p\tValue\t%d\t\t%p \n", ptr, *ptr, *ptr);

	
	
}
