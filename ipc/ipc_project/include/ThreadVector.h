#ifndef __TREADVECTOR_H__
#define __TREADVECTOR_H__

#include <pthread.h>

typedef struct ThreadV ThreadV; 

ThreadV* ThreadV_Create(size_t _nThreads);

/*join the thread*/

void ThreadV_Destroy(ThreadV* _threadV);

int ThreadV_Start(ThreadV* _threadV, pthread_t** _thread);


/*notjoin the thread*/

void ThreadV_Stop(ThreadV* _threadV, pthread_t* _tread);

#endif /*__TREADVECTOR_H__*/
