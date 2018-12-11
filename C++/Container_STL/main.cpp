#include <iostream>

using namespace std;

#define TEMPLATE_TEMPLATE 

#include "tContainer_t.h"



int main()
{
	/*
	*/
	int* i1 = new int;
	int* i2 = new int;
	int* i3 = new int;
	int* i4 = new int;
	int* i5 = new int;
	int *valPtr;	
	size_t size;
	bool boo;

	*i1 = 1;
	*i2 = 2;
	*i3 = 3;
	*i4 = 4;
	*i5 = 5;

	
	#ifndef TEMPLATE_TEMPLATE
	
		tContainer_t< int, list<int*> > container;
		
	#else
	
		tContainer_t< int, list > container;
		
	#endif /*TEMPLATE_TEMPLATE*/
	
	size = container.Size();
	
	cout << "size = " << size << endl;
	
	container.PushBack(i1);
	container.PushBack(i2);
	container.PushBack(i3);
	container.PushBack(i4);
	container.PushBack(i5);
	
	size = container.Size();
	
	cout << "size = " << size << endl;
	
	valPtr = container.Begin();
	
	cout << "begin = " << *valPtr << endl;
	
	valPtr = container.End();
	
	cout << "end = " << *valPtr << endl;
/*	
*/
	valPtr = container.Find(*i3);
	
	cout << "find = " << *valPtr << endl;

	valPtr = container.Remove(3);
	
	cout << *valPtr <<	endl;
	
	boo = container.RemoveNDelete(2);
	
	cout << boo <<	endl;
	
	container.Print();
	
	valPtr = container[1];
	
	cout << *valPtr <<	endl;

	container.RemoveNDeleteAll();
	
	cout << "print after delete all:" <<	endl;
	
	container.Print();
	
	return 0;
}
