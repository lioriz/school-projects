#include <stdio.h>


void test1()
{
    FILE* fp;

    fp = fopen("config.txt", "r");
    
    if(fp == NULL)
    {
        printf("not good\n");
    }    

    while(!feof(fp))
    {
        printf("%c\n", fgetc(fp));
    }
}


void test2()
{
    FILE* fp;
    char str[500];
    fp = fopen("config.txt", "r");
    
    if(fp == NULL)
    {
        printf("not good\n");
    }    

    while(!feof(fp))
    {

        printf("%s\n", fgets(str, 500, fp));
    }
}

void test3()
{
    FILE* fp;
    char str[500];

    fp = fopen("config.txt", "r");
    
    if(fp == NULL)
    {
        printf("not good\n");
    }    

    while(!feof(fp))
    {
        fscanf(fp, "%s", str);
        printf("%s\n", str);
    }
}




int main()
{
    test1();
    test2();
    test3();

    return 0;
}