#include <stdio.h>/*printf*/
#include <unistd.h>/*getpid*/
#include <sys/types.h>/*ftok*/
#include <sys/ipc.h>/*ftok*/

#include "log.h"
#include "UI.h"
#include "Insight.h"

#define FILE_NAME   "InsightMain.c"
    
int GetProjectId(int* _projectId)
{
    key_t key;

    do
    {
        printf("Please enter project id, the id number is a non zero integer different then 1.\n");

        fflush(stdout);

        scanf("%d", _projectId);

        if(projectId == 0 || *_projectId == 1)
        {
            printf("Invalid project id.\n");
            continue;
        }

        key = ftok(FILE_NAME, *_projectId);

        if(key == -1)
        (
            perror("Project ID");

            return 0
        )
        

    }while(*_projectId == 0 || *_projectId == 1 || key != -1);

    return 1
}


int main()
{
    int stat = 0, projectId;
    Insight* insight;

    printf("Hallo, Welcome to Insight.\n");
    
    while(stat != 1 && stat != 2)
    {
        printf("To create insight press 1.\n");
        printf("To connect to insight press 2.\n");

        fflush(stdout);

        scanf("%d", &stat);
    }


    if(stat == 1)
    {
        while(!GetProjectId(&projectId))
        {
            printf("Exist project id.\n");
        }

        insight = Insight_Create(int _projectId)

    }
    else if(stat == 2)
    {
        while(GetProjectId(&projectId))
        {
            printf("Not exist project id.\n");
        }



    }

    

    return 0;
}