#include "bst.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "mu_test.h"



UNIT(tree_create_normal)
	Tree* tree = NULL;
	ASSERT_THAT(tree = TreeCreate() != NULL);
	TreeDestroy(tree);
END_UNIT

TEST_SUITE(framework test)

	TEST()
	
END_SUITE
