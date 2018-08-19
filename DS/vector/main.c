#include "vector.h"
#include "tests.h"
#include "stack.h"

int main()
{
	Vector* vector=NULL;
	
	TestCreate(vector);
	TestAdd(vector);
	TestGet(vector);
	TestSet(vector);
	TestItemNum(vector);
	return 0;
}
