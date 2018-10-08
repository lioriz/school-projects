#include <stdio.h>
#include "list.h"

# define PRINTLOG(str) WriteLog(str, __func__, __FILE__, __LINE__, __TIME__)

void WriteLog(const char* _str, const char* _func, const char* _FILE, const int _LINE, const char* _TIME)
{
    printf("%s func %s, in file %s, in line %d, time is %s.\n", _str, _func, _FILE, _LINE, _TIME);
}

int main()
{
    List* list;
    int item = 4;

    PRINTLOG("Before");

    list = List_Create();

    PRINTLOG("Before");

    List_PushHead(list, &item);

    PRINTLOG("Before"); 

    List_Destroy(&list, NULL);

    PRINTLOG("Before");

    return 0;
}