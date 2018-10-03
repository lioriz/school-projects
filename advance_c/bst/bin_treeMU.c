#include <stdio.h>

# include "bin_tree.h"
#include "mu_test.h"

#define NUM_OF_TESTS 100



/***********************
null_test
***********************/
UNIT(null_test)

    BSTree *tree;

    tree = BSTree_Create(NULL);
    ASSERT_THAT(tree == NULL); 

END_UNIT

TEST_SUITE(framework test)
	
	TEST(null_test)

END_SUITE
