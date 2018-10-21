#include <stdio.h>

#include "HashMap.h"
#include "mu_test.h"

# define NUM_OF_TEST 1000

size_t HashFunc1(const void* _key)
{
	return *(int*)_key * 17;
}


int EqualityFunc1(const void* _firstKey, const void* _secondKey)
{
	return (*(int*)_firstKey == *(int*)_secondKey);
}


int	KeyValueActionFunc1(const void* _key, void* _value, void* _context)
{
	return 0;
}

/*************************************************************************/

UNIT(null_tests)
	
	HashMap* map;
	      
	map = HashMap_Create(0, HashFunc1, EqualityFunc1);
	ASSERT_THAT(map == NULL);
	
	map = HashMap_Create(4, NULL, EqualityFunc1);
	ASSERT_THAT(map == NULL);
	
	map = HashMap_Create(3, HashFunc1, NULL);
	ASSERT_THAT(map == NULL);
	
END_UNIT

UNIT(normal_tests)
	
	HashMap* map;

	map = HashMap_Create(7, HashFunc1, EqualityFunc1);
	ASSERT_THAT(map != NULL);
	
	HashMap_Destroy(&map, NULL, NULL);

END_UNIT




TEST_SUITE(framework test)

	TEST(null_tests)
	TEST(normal_tests)
	
END_SUITE

