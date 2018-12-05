#include <string.h>

#include <iostream>

using namespace std;

#include "MemoryPage.h"
#include "MemoryPool.h"

/*****************
WriteTest
******************/
size_t WriteTest(MemManager* _mem, const char* _data, size_t _dataSize)
{
    return _mem->Write(_data, _dataSize);
}

/*****************
WritePositionTest
******************/
size_t WritePositionTest(MemManager* _mem, const char* _data, size_t _position, size_t _dataSize)
{
    return _mem->Write(_data, _position, _dataSize);
}

/*****************
ReadTest
******************/
size_t ReadTest(MemManager* _mem, char* _data, size_t _dataSize)
{
    return _mem->Read(_data, _dataSize);
}

/*****************
ReadPositionTest
******************/
size_t ReadPositionTest(MemManager* _mem, char* _data, size_t _position, size_t _dataSize)
{
    return _mem->Read(_data, _position, _dataSize);
}

int main()
{
    int end = 8;
    MemPage* page = new MemPage(end);
    MemPool* pool = new MemPool();
    char first[] = "1234";
    char second[] = "5678";
    char third[] = "9012";
  
    char ok[] = "Iterators specifying a range of elements. Copies of the elements in the range [first,last) are inserted at position (in the same order). Notice that the range includes all the elements between first and last, including the element pointed by first but not the one pointed by last. The function template argument InputIterator shall be an input iterator type that points to elements of a type from which value_type objects can be constructed.";
  
    char buff[1024];

    WriteTest(page, first, strlen(first));

    WriteTest(page, second, strlen(second));

    WriteTest(page, third, strlen(third));

    WritePositionTest(page, third, 1, strlen(third));

    WritePositionTest(page, "\0", end, 1);

    ReadPositionTest(page, buff, 0, end);
  
    cout << buff << endl;

    WriteTest(pool, ok, strlen(ok));

    WritePositionTest(pool, "\0", strlen(ok) + 1, 1);

    ReadPositionTest(pool, buff, 0, strlen(ok) + 2);

    cout << buff << endl;
    
    return 0;
}