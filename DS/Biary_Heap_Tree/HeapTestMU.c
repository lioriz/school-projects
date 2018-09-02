#include "Vector.h"
#include "Heap.h"
#include "mu_test.h"
#include <stdio.h>


UNIT(heap_build_normal)
	int i;
	Heap* heap;
	Vector* vector = NULL;
	vector = VectorCreate(3, 3);
	ASSERT_THAT(vector != NULL);
	for(i = 0 ; i < 10 ; ++ i)
	{
		ASSERT_THAT(VectorAdd(vector, i) == ERR_OK);
	}
	heap = HeapBuild(vector);
	ASSERT_THAT(heap != NULL);
	VectorPrint(vector);
	VectorDestroy(vector);
	
END_UNIT



TEST_SUITE(framework test)

	TEST(heap_build_normal)
	
END_SUITE
