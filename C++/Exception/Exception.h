#ifndef __EXCEPTION_H__
#define __EXCEPTION_H__

#include <string>

using namespace std;

template <class T> class Exception_t
{
    public:
        ~Exception_t(){}
        Exception_t(){}
        void ExceptionThrow(T _val, string _file, int _line, string _description);

        const string& GetFile();
        int GetLine();
        const string& GetDescription();
        const T& GetVal();
    
    private:
        
        T val;
        string file;
        int line;
        string description;
};

template <class T>
void Exception_t<T>::ExceptionThrow(T _val, string _file, int _line, string _description)
{
    val = _val;
    file = _file;
    line = _line;
    description = _description;

    throw *this;
}

template <class T>
const string& Exception_t<T>::GetFile()
{
    return file;
}

template <class T>
int Exception_t<T>::GetLine()
{
    return line;
}

template <class T>
const string& Exception_t<T>::GetDescription()
{
    return description;
}

template <class T>
const T& Exception_t<T>::GetVal()
{
    return val;
}


#endif /*__EXCEPTION_H__*/