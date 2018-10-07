# include <stdio.h>
# include <pthread.h>

# define NUM_OF_TESTS 10

void* PrintFunc(void* _tid)
{
    printf("hi i am %d\n", *(int*)_tid);
    pthread_exit(_tid);
}

int main()
{
    int status, i, a[] = {0,1,2,3,4,5,6,7,8,9};

    pthread_t threads[NUM_OF_TESTS];

    for(i = 0 ; i < NUM_OF_TESTS ; ++i)
    {
        status = pthread_create(&threads[i], NULL, PrintFunc, (void*)&a[i]);
        if(status != 0)
        {
            break;
        }
    }
    for(i = 0 ; i < NUM_OF_TESTS ; ++i)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}