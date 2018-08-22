#ifndef __LINK_H__
#define __LINK_H__

typedef struct person Person;

struct person
{
	int m_id;
	char m_name[128];
	int m_age;
	Person* m_next;
};
/*add remarcs*/
Person* ListInsertHead(Person* _head, Person* _p);
Person* ListRemoveHead(Person* _head, Person** _item);
Person* ListInsertByKey(Person* _head, int _key, Person* _p);/*if new key = old key we dont insert _p*/
Person* ListInsertByKeyRec(Person* _head, int _key, Person* _p);
Person* ListRemoveByKey(Person* _head, int _key, Person** _p);
Person* ListRemoveByKeyRec(Person* _head, int _key, Person** _p);

void PrintList(Person* _head);

#endif /*__LINK_H__*/
