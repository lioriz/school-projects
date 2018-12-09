#include "Exception.h"
#include <iostream>
#include <string>

using namespace std;

void ThrowFunc()
{
    Exception_t<int> ex;
    
    ex.ExceptionThrow(7987, __FILE__, __LINE__, "TEST");
}

int main()
{
    try
    {
        ThrowFunc();
    }
    catch(Exception_t<int>& _ex)
    {
        cout << "file " << _ex.GetFile() << " line " << _ex.GetLine() << " description " <<  _ex.GetDescription() << " return val " << _ex.GetVal() << endl; 
    }

    return 0;
}