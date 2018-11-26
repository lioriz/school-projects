#ifndef __MUTEX_H__
#define __MUTEX_H__

typedef struct Mutex Mutex;



Mutex* Mutex_Create(size_t _capecity);

void Mutex_Destroy(Mutex* _mutex);

int Mutex_Lock(Mutex* _mutex, size_t _index);

int Mutex_Unlock(Mutex* _mutex, size_t _index);


#endif /*__MUTEX_H__*/