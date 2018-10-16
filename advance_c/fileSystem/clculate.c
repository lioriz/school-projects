#include <dlfcn.h>
#include <stdin.h>
#include <stdlib.h>

typedef enum
{

} operation

typedef (op*)(int _first, int _second);

int main(int argc, char* argv[])
{
    int first, second;
    op handle;


    if(isNotValid(argc, argv))
    {
        printf("Invalid input\n");
        return 0;
    }

    first = atoi(argv[1]);
    second = atoi(argv[2]);

    handle = dlopen(name[operation], RTLD_LAZY);
    
    if (!handle) {
        fprintf(stderr, "%s\n", dlerror());
        exit(EXIT_FAILURE);
    }


}