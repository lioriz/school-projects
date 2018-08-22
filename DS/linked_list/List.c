#include "List.h"
#include <stdio.h>
/***********************/
/*ListInsertHead*/
/***********************/
Person* ListInsertHead(Person* _head, Person* _p)
{
	if(_head == NULL)
	{
		return _p;
	}
	if(_p == NULL)
	{
		return _head;
	}
	_p->m_next = _head;
	return _p;
}

Person* ListRemoveHead(Person* _head, Person** _item)
{
	if(_head == NULL || _item == NULL)
	{
		return _head;
	}
	*_item = _head; /*TODO add remove old head m_next*/
	return _head->m_next;
}
Person* ListInsertByKey(Person* _head, int _key, Person* _p)
{
	Person* head_tmp = _head;/*TODO use key and not _p->m_id, */
	if(_head == NULL)
	{
		return _p;
	}
	if(_p == NULL)
	{
		return _head;
	}
	if(_p->m_id < _head->m_id)
	{
		_p->m_next = _head;
		return _p;
	}
	do
	{
		if(head_tmp->m_id == _p->m_id)
		{
			return _head;
		}
		if(head_tmp->m_next->m_id > _p->m_id || head_tmp->m_next == NULL)
		{
			_p->m_next = head_tmp->m_next;
			head_tmp->m_next = _p;
			break;
		}
		head_tmp = head_tmp->m_next;
	}
	while(head_tmp == NULL);
	return _head;
}
Person* ListInsertByKeyRec(Person* _head, int _key, Person* _p);/*TODO the principale is to return the vakue from the recursion.
head->next = recursion();
return head;
תנאי עצירה כשהמפתח מתאים או כשהראש הוא NULL
*/
Person* ListRemoveByKey(Person* _head, int _key, Person** _p);/*TODO pay atention to the index*/
Person* ListRemoveByKeyRec(Person* _head, int _key, Person** _p);/*TODO same principale*/

void PrintList(Person* _head);
