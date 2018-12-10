#include <iostream>

using namespace std;

#include "tContainer_t.h"

template <class T>
class Preb
{
	public:
	
		~Preb() {}
		Preb(T _compareTo);
		bool operator()(T& _compare);
	
	private:
	
		T compareTo;
};


template <class T>
Preb<T>::Preb(T _compareTo)
{
	compareTo = _compareTo;
}

template <class T>
bool Preb<T>::operator()(T& _compare)
{
	if(compareTo == *_compare)
	{
		return true;
	}
	
	return false;;
}





int main()
{
	/*
	*/
	int* i1 = new int;
	int* i2 = new int;
	int* i3 = new int;
	int* i4 = new int;
	int* i5 = new int;
	int val, *valPtr;	
	size_t size;

	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4 = 4;
	*i5 = 5;

	tContainer_t< int, vector<int*> > container;
	
	size = container.Size();
	
	cout << "size = " << size << endl;
	
	container.PushBack(*i1);
	container.PushBack(*i2);
	container.PushBack(*i3);
	container.PushBack(*i4);
	container.PushBack(*i5);
	
	size = container.Size();
	
	cout << "size = " << size << endl;
	
	val = container.Begin();
	
	cout << "begin = " << val << endl;
	
	val = container.End();
	
	cout << "end = " << val << endl;
/*	
	&valPtr = container.Find(Preb<int>(1));
	
	cout << "find = " << val << endl;
*/

	valPtr = (int*)container.Remove(3);
	
	cout << *valPtr <<	endl;
	
	container.Print();
	
	valPtr = container[2];
	
	cout << *valPtr <<	endl;

	container.RemoveAll();
	
	container.Print();
	
	return 0;
}
