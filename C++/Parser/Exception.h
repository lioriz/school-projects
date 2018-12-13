#ifndef __EXCEPTION_H__
#define __EXCEPTION_H__

#include <string>

using namespace std;

template <class T> class Exception_t
{
    public:
        ~Exception_t(){}
        Exception_t(const T& _val, const string& _file, int _line, const string& _description);

        const string& GetFile() const;
        int GetLine() const;
        const string& GetDescription() const;
        const T& GetVal() const;
    
    private:
        
        T val;
        string file;
        int line;
        string description;
};

template <class T>
Exception_t<T>::Exception_t(const T& _val, const string& _file, int _line, const string& _description)
{
    val = _val;
    file = _file;
    line = _line;
    description = _description;
}

template <class T>
const string& Exception_t<T>::GetFile() const
{
    return file;
}

template <class T>
int Exception_t<T>::GetLine() const
{
    return line;
}

template <class T>
const string& Exception_t<T>::GetDescription() const
{
    return description;
}

template <class T>
const T& Exception_t<T>::GetVal() const
{
    return val;
}


#endif /*__EXCEPTION_H__*/
