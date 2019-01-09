#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <string.h>
typedef enum
{
    ADD = 0,
    SUB,
    MULTY,
    DIV,
    OP_NUM
} Operation;

typedef double (*op)(double _first, double _second);

int IsNotValid(int _argc, char* _argv[])
{
    if(_argc != 4 || _argv == NULL)
    {
        return 1;
    }
    
    if(!strcmp(_argv[2], "+") || !strcmp(_argv[2], "-") || !strcmp(_argv[2], "*") || !strcmp(_argv[2], "/"))
    {
        return 0;
    }

    return 1;
}

Operation OperationToDo(char* op)
{
    switch(*op)
    {
        case('+'):
            return ADD;
        case('-'):
            return SUB;
        case('*'):
            return MULTY;
        case('/'):
            return DIV;
    }

    return OP_NUM;
}

int main(int argc, char* argv[])
{
    double first, second;
    void* handle;
    char* name[] = {"../../LIB/libadd.so", "../../LIB/libsub.so", "../../LIB/libmulty.so", "../../LIB/libdiv.so"};
    op calculFunc;
    Operation operation;


    if(IsNotValid(argc, argv))
    {
        printf("Invalid input\n");
        return 0;
    }

    first = atoi(argv[1]);
    second = atoi(argv[3]);

    operation = OperationToDo(argv[2]);

    handle = dlopen(name[operation], RTLD_LAZY);
    
    if (!handle) 
    {
        printf("cant open lib\n");
        return 0;
    }

    *(void **) (&calculFunc) = dlsym(handle, "calculate");

    printf("%s %s %s = %.2f\n", argv[1], argv[2], argv[3], calculFunc(first, second));

    dlclose(handle);

    return 0;
}



