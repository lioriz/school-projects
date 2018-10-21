#include "HashMap.h"
#include "mu_test.h"
#include <stdio.h>

# define NUM_OF_TEST 1000

size_t HashFunction(const void* _key)
{
	return *(int*)_key * 17;
}


int EqualityFunction(const void* _firstKey, const void* _secondKey)
{
	return (*(int*)_firstKey == *(int*)_secondKey);
}


int	KeyValueActionFunction(const void* _key, void* _value, void* _context)
{
	return 0;
}



UNIT(null_tests)
	
	HashMap* map;
	
	map = HashMap_Create(0, HashFunction, EqualityFunction);
	
END_UNIT

UNIT(normal_tests)
	
	
END_UNIT




TEST_SUITE(framework test)

	TEST(null_tests)
	TEST(normal_tests)
	
END_SUITE

