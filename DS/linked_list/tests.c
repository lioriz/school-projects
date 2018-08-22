#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "mu_test.h"
#include "List.h"
/******PERSON_CREATE*******/
Person* PersonCreate(int _id, char* _name, int _age)
{
	int i;
	Person*  person_t = malloc(sizeof(Person));
	if(person_t == NULL)
	{
		return NULL;
	}
	person_t->m_id = _id;
	for(i = 0 ; _name[i] == '\0' ; i++)
	{
	person_t->m_name[i] = _name[i];	
	}
	person_t->m_age = _age;
	person_t->m_next = NULL;
	return person_t;
} 
/******PERSON_CREATE_AMOUNT*******/

/*Person* PersonCreate(int _id, char* _name, int _age)
{
	int i;
	Person*  person_t = malloc(sizeof(Person));
	if(person_t == NULL)
	{
		return NULL;
	}
	person_t->m_id = _id;
	for(i = 0 ; _name[i] == '\0' ; i++)
	{
	person_t->m_name[i] = _name[i];	
	}
	person_t->m_age = _age;
	person_t->m_next = NULL;
	return person_t;
}*/

/******PERSON_DESTROY*******/
void PersonDestroy(Person* _head)
{
	Person* person_t = NULL;
	if(_head == NULL)
	{
		return;
	}
	do
	{
		person_t = _head->m_next;
		free(_head);
		_head = person_t;
	}
	while(_head != NULL);
}


/***********************************************/
/*****************    TESTS    *****************/
/***********************************************/

UNIT(insert_head_normal_input)
	Person* person_head = PersonCreate(301, "lior", 30);
	Person* person_p = PersonCreate(321, "lior", 30);
	ASSERT_THAT( ListInsertHead(person_head, person_p) == person_p);
	PersonDestroy(person_head);
	PersonDestroy(person_p);
END_UNIT

UNIT(insert_head_null_p)
	Person* person_head = PersonCreate(301, "lior", 30);
	ASSERT_THAT( ListInsertHead(person_head, NULL) == person_head);
	PersonDestroy(person_head);
END_UNIT

UNIT(insert_head_null_head)
	Person* person_p = PersonCreate(301, "lior", 30);
	ASSERT_THAT( ListInsertHead(NULL, person_p) == person_p);
	PersonDestroy(person_p);
END_UNIT

UNIT(insert_head_null_head_n_p)
	ASSERT_THAT( ListInsertHead(NULL, NULL) == NULL);
END_UNIT

UNIT(remove_head_normal_input)
	Person* person_head_1 = PersonCreate(301, "lior", 30);
	Person* person_head_2 = PersonCreate(302, "lior", 30);
	Person* person_p;
	person_head_2 = ListInsertHead(person_head_1, person_head_2);
	ASSERT_THAT( ListRemoveHead(person_head_2, &person_p) == person_head_1);
	PersonDestroy(person_head_1);
	PersonDestroy(person_head_2);
END_UNIT

UNIT(remove_head_null_p)
	Person* person_head = PersonCreate(301, "lior", 30);
	ASSERT_THAT( ListRemoveHead(person_head, NULL) == person_head);
	PersonDestroy(person_head);
END_UNIT

UNIT(remove_head_null_head)
	Person* person_p;
	ASSERT_THAT( ListRemoveHead(NULL, &person_p) == NULL);
END_UNIT

UNIT(remove_head_null_head_n_p)
	ASSERT_THAT( ListRemoveHead(NULL, NULL) == NULL);
END_UNIT




TEST_SUITE(Linked_List)
	TEST(insert_head_normal_input)
	TEST(insert_head_null_p)
	TEST(insert_head_null_head)
	TEST(insert_head_null_head_n_p)
	TEST(remove_head_normal_input)
	TEST(remove_head_null_p)
	TEST(remove_head_null_head)
	TEST(remove_head_null_head_n_p)
END_SUITE
