#include <stdio.h>

#pragma pack(push, 4)
struct person
{
    long year;
    int age;
    short grade;
};
#pragma pack(pop)


void func(void* _a, int int_param, char char_param)
{
    char* viod_param = _a;
    long long_var;
    short sort_var;
    char char_var[20];
    int int_var;

    struct person size;



    printf("%lu\n", sizeof(size));

    printf("int_param - char_param = %ld; \nviod_param - &int_param = %ld; \nviod_param - &char_param = %ld; \nviod_param - &int_var = %ld; \nviod_param - &long_var = %ld; \nviod_param - &sort_var = %ld; \nviod_param - &char_var = %ld;\n", (char*)&int_param - (char*)&char_param ,viod_param - (char*)&int_param, viod_param - (char*)&char_param, viod_param - (char*)&int_var, viod_param - (char*)&long_var, viod_param - (char*)&sort_var, viod_param - (char*)&char_var);


}

int main()
{
    long a;

    func(&a, 4, 'a');

    return 0;
}