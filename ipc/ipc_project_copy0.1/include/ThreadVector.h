#ifndef __TREADPOOL_H__
#define __TREADPOOL_H__

#include <pthread.h>

typedef struct ThreadP ThreadP; 

ThreadP* ThreadP_Create(size_t _nThreads);

/*join the thread*/

void ThreadP_Destroy(ThreadP* _ThreadP);

int ThreadP_Start(ThreadP* _threadP, pthread_t** _thread);


/*notjoin the thread*/

void ThreadP_Stop(ThreadP* _threadP, pthread_t* _tread);

#endif /*__TREADPOOL_H__*/
