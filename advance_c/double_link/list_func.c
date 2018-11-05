#include <stdio.h>
#include <stdlib.h>

#include "list_functions.h"

/*****************
ListItr_FindFirst
******************/
ListItr ListItr_FindFirst(ListItr _begin, ListItr _end, PredicateFunction _predicate, void* _context)
{
	if(_begin == NULL || _end == NULL || _predicate == NULL || _context ==NULL)
	{
		return NULL;
	}
	
	for(; ListItr_Equals(_begin , _end) != 0 ; _begin = ListItr_Next(_begin))
	{
		if(_predicate(ListItr_Get(_begin), _context))
		{
			break;
		}
	}
	
	return _begin;		
}

/*****************
ListItr_CountIf
******************/
size_t ListItr_CountIf(ListItr _begin, ListItr _end, PredicateFunction _predicate, void* _context)
{
	int count;
	
	if(_begin == NULL || _end == NULL || _predicate == NULL || _context ==NULL)
	{
		return 0;
	}
	
	for(count = 0 ; ListItr_Equals(_begin , _end) != 0 ; _begin = ListItr_Next(_begin))
	{
		if(_predicate(ListItr_Get(_begin), _context))
		{
			++count;
		}
	}
	
	return count;		
	
}
/*****************
ListItr_ForEach
******************/
ListItr ListItr_ForEach(ListItr _begin, ListItr _end, ListActionFunction _action, void* _context)
{
	if(_begin == NULL || _end == NULL || _action == NULL || _context ==NULL)
	{
		return 0;
	}
	
	for(; !ListItr_Equals(_begin , _end) ; _begin = ListItr_Next(_begin))
	{
		if(!_action(ListItr_Get(_begin), _context))
		{
			break;
		}
	}
	
	return _begin;		
}
/*****************
ListItr_Sort
******************//*TODO*/
void ListItr_Sort(ListItr _begin, ListItr _end, LessFunction _less);
/*TODO*/

/*****************
ListItr_Splice
******************/
ListItr ListItr_Splice(ListItr _dest, ListItr _begin, ListItr _end)
{
	if(_begin == NULL || _end == NULL || _dest ==NULL)
	{
		return NULL;
	}
	
	while(ListItr_Equals(_begin , _end) != 0)
	{
		_end = ListItr_Prev(_end);
		_dest = ListItr_InsertBefore(_dest, ListItr_Get(_end));
		free(_end);
	}
	
	return _begin;		
}
/*****************
ListItr_Merge
******************/
ListItr ListItr_Merge(ListItr _destBegin, ListItr _firstBegin, ListItr _firstEnd,
			ListItr _secondBegin, ListItr _secondEnd, LessFunction _less);
/*
{
	ListItr itr;
	
	while(ListItr_Equals(_firstBegin , _firstEnd) != 0 || ListItr_Equals(_secondBegin , _secondEnd) != 0)
	{
		
	}
}
*/












