#include <iostream>
#include <vector>

using namespace std;

#include "MemoraryPage.h"
#include "MemoraryManager.h"
#include "MemoraryPool.h"


MemPool();
MemPool(int _capacity);
MemPool(MemPool& _pool);

virtual int Read(void* _data, int _size);
virtual int Read(void* _data, int _position, int _size);
virtual int Write(void* _data, int _size);
virtual int Write(void* _data, int _position, int _size);
