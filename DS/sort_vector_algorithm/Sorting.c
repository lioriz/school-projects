#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "Sorting.h"
#define AVERAGE(A, B) (((A) + (B)) / 2)

typedef int (*GetKey)(int _value);

static int base;
static int dig;

/*********************
GetKey
*********************/
static int Key(int _value)
{
	int i;
	for(i = 0 ; i < dig - 1 ; ++i)
	{
		_value /= base;
	}
	return _value % base;
}

/*******************
BIGGEST_TO_END
*******************/

Status BiggestToEnd(Vector* _vec, int _from, int _to, KeyCompare _func)
{
	Status isSorted = SORTED;
	int i , first, second;
	for(i = _from ; i < _to ; ++i)
	{
		VectorGet(_vec, i - 1, &first);
		VectorGet(_vec, i, &second);
		if(_func(first, second) < 0)/*check if the previous element is bigger, if it is swap and flag that it is unsorted*/
		{
			VectorSet(_vec, i - 1, second);
			VectorSet(_vec, i, first);
			isSorted = UNSORTED;
		}
	}
	return isSorted;
}
/*******************
SMALLEST_TO_BEGINNING
*******************/

Status SmallestToBeginning(Vector* _vec, int _from, int _to, KeyCompare _func)
{
	Status isSorted = SORTED;
	int i , first, second;
	for(i = _from ; i > _to ; --i)
	{
		VectorGet(_vec, i - 1, &first);
		VectorGet(_vec, i, &second);
		if(_func(first, second) < 0)/*check if the previous element is bigger, if it is swap and flag that it is unsorted*/
		{
			VectorSet(_vec, i - 1, second);
			VectorSet(_vec, i, first);
			isSorted = UNSORTED;
		}
	}
	return isSorted;
}
/*******************
QUICK_SORT_FUNC
*******************/
/**
 * @brief Quick Sort func
 * 	First divides a large list into two smaller sub-lists:
 * 		a. the smaller elements and
 * 		b. the bogger elements.
 * Quick Sort func then recursively sorts the sub-lists.
 * Complexity: for sorted array - O(n^2). for random array - O(nlogn)
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_from: start index 
 * @param[in]		_to: end index
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
ADTErr QuickSortFunc(Vector* _vec, int _from, int _to, KeyCompare _func)
{	
	int leftIndex  = _from, iPiv = _to, pivot, prePiv, left;/*leftIndex -> index that point on the elements on the left side, iPiv -> index that point on the pivot on the right side*/ 
	
	if(NULL == _vec)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	if((iPiv - leftIndex) < 1) return ERR_OK;/*stop condition when the length of the array is zero*/
	
	while(leftIndex != iPiv)/*break the loop when the indexes are equal*/
	{
		
		VectorGet(_vec, iPiv, &pivot);
		VectorGet(_vec, leftIndex, &left);
		VectorGet(_vec, iPiv - 1, &prePiv);
		
		if(_func(left, pivot) >= 0)/*if the element pointed by leftIndex and the pivot are in order advence leftIndex*/
		{
			++leftIndex;
			continue;
		}
		
		VectorSet(_vec, iPiv, left);/*three elements swap*/
		VectorSet(_vec, leftIndex, prePiv);
		VectorSet(_vec, iPiv - 1, pivot);
		
		--iPiv;
	}
	
	QuickSortFunc(_vec, _from, iPiv - 1 , _func);/*quick sort for the left side*/
	QuickSortFunc(_vec, iPiv + 1, _to, _func);/*quick sort for the right side*/
	
	return ERR_OK;
}
/*******************
MERGE_INSERT_VAL
*******************/
/*insert the value to the vector, advence the vector ans the sublist index and short the sublist length*/
void MergeInsertVal(Vector* _vec, int* _vecIndex, int* _fromIndex, int* _fromLen, int _fromVal)
{ 
	VectorSet(_vec, (size_t)*_vecIndex, _fromVal);
	++*_vecIndex;
	++*_fromIndex;
	--*_fromLen;
}
/*******************
MARGE_SUBLISTS
*******************/
/*merge and sort the returned sorted sublists into one sorted list*/
void MargeSublists(Vector* _vecFrom, Vector* _vecTo, int _from, int _to, KeyCompare _func)
{
	int leftVal, rightVal, leftLen, rightLen, leftIndex, rightIndex, toIndex; 
	
	leftLen = AVERAGE(_from, _to) - _from + 1;/*initialize the sub lists length*/
	rightLen = _to - AVERAGE(_from, _to);
	
	leftIndex = _from;/*initialize the indexes*/
	rightIndex = AVERAGE(_from, _to) + 1;
	toIndex = _from;
	
	while(leftLen != 0 || rightLen != 0)/*the loop goes on until bouth of the sublists length are zero*/
	{
		VectorGet(_vecFrom, leftIndex, &leftVal);
		VectorGet(_vecFrom, rightIndex, &rightVal);
		
		if(leftLen > 0 && rightLen > 0)/*if bouth of the sublists length bigger then zero*/
		{
			if(_func(leftVal, rightVal) >= 0)
			{
				MergeInsertVal(_vecTo, &toIndex, &leftIndex, &leftLen, leftVal);
			}
			else
			{
				MergeInsertVal(_vecTo, &toIndex, &rightIndex, &rightLen, rightVal);
			}
		}
		
		else if(leftLen)/*else, if one sublist length is zero insert the other*/
		{
			MergeInsertVal(_vecTo, &toIndex, &leftIndex, &leftLen, leftVal);
		}
		
		else
		{
			MergeInsertVal(_vecTo, &toIndex, &rightIndex, &rightLen, rightVal);
		}
	}
}
/*******************
MERGE_SORT_FUNC
*******************/
/**
 * @brief Merge Sort func
 * 		Divide the unsorted list into two sublists, sort each sublist
 * recursively, and then merge the two sublists back into one sorted list
 * Complexity:
 * 		Time  - O(nlogn)
 *		Space - O(n)
 * @param[in-out]	_vectorFrom: to be sorted
 * @param[in]		_vectorTo: temporary vector, fill with the sorted merged sublists
 * @param[in]		_from: start index 
 * @param[in]		_to: end index
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
void MergeSortFunc (Vector* _vecFrom, Vector* _vecTo, int _from, int _to, KeyCompare _func)
{
	int i, element;
	
	if((_to - _from) < 1) return;/*stop condition when the vector length is les then one*/
	
	MergeSortFunc (_vecFrom, _vecTo,   _from,                     AVERAGE(_from, _to),   _func);/*left side*/
	MergeSortFunc (_vecFrom, _vecTo,   AVERAGE(_from, _to) + 1,   _to,                   _func);/*right side*/
	
	MargeSublists(_vecFrom, _vecTo, _from, _to, _func);/*merge and sort the returned sorted sublists into one sorted list*/
	
	for(i = _from ; i <= _to ; ++i)
	{
		VectorGet(_vecTo, i, &element);
		VectorSet(_vecFrom, i, element);
	} 
}
/*******************
SORT_CREATE_VECTOR
*******************/
Vector* SortCreateVector(size_t _len)
{
	Vector* vec;
	int i; 
	
	vec = VectorCreate(_len, 3);
	
	for(i = 0 ; i < _len ; ++i)/*initializing the vector*/
	{
		VectorAdd(vec, 0);
	}
	return vec;
}
/*******************
BUBBLESORT
*******************/
/**
 * @brief Bubble Sort
 * 		works by repeatedly stepping through the list to be sorted,
 * 		comparing each pair of adjacent items and swapping them if they are in the wrong order.
 * Complexity: for sorted array - O(n). for random array - O(n^2).
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
ADTErr BubbleSort (Vector* _vec, KeyCompare _func)
{
	int i;
	size_t len; 
	Status isSorted = SORTED;
	
	if(NULL == _vec)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	VectorItemsNum(_vec, &len);
	for(i = 0 ; i < len ; ++i) /*giong over the array and check for each element if sorted*/
	{
		isSorted = BiggestToEnd(_vec, 1, (int)(len - i), _func);/*giong over the array, swap the biggest element to the end*/
		if(isSorted == SORTED) break;
	}
	
	return ERR_OK;
}
/*******************
SHAKESORT
*******************/
/**
 * @brief Shake Sort
 * 		The algorithm differs from bubble sort in that it sorts
 * 	in both directions on each pass through the list.
 * 	shaking sort is better than bubble sort becouse of the option
 * 	to move objects backwards.
 * Performance:
 * 		2 times better than bubble sort, e.g.
 * {5,4,3,2,1} - bubble sort 4 passes, shake sort only 2
 * Complexity: for sorted array - O(n). for random array - O(n^2).
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
ADTErr ShakeSort(Vector* _vec, KeyCompare _func)
{
	int i;
	size_t len; 
	Status isSorted = SORTED;
	
	if(NULL == _vec)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	VectorItemsNum(_vec, &len);
	for(i = 0 ; i < len ; ++i) /*giong over the array and check for each element if sorted*/
	{
		isSorted = BiggestToEnd(_vec, (i + 1), (int)(len - i), _func);/*giong over the array, swap the biggest element to the end*/
		if(isSorted == SORTED) break;
				
		isSorted = SmallestToBeginning(_vec, (int)(len - 1 - i), i, _func);/*giong over the array, swap the smallest element to the begining*/
		if(isSorted == SORTED) break;
	}
	
	return ERR_OK;
}
/*******************
INSERTIONSORT
*******************/
/**
 * @brief Insertion Sort
 * 		a comparison sort in which the sorted array (or list) is built
 * 	one entry at a time.
 * The insertion sort is better than bubble sort especially for an almost
 * sorted array it will have much less operations than bubble sort:
 * e.g. {2,3,4,5,1} - bubble sort 5 comparisons, insertion - only one
 * Complexity: for sorted array - O(n). for random array - O(n^2).
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
ADTErr InsertionSort (Vector* _vec, KeyCompare _func)
{
	int i, j, tmp, first, second; 
	size_t len;
	if(NULL == _vec)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	VectorItemsNum(_vec, &len);
	for(i = 1 ; i < len ; ++i)/*giong over the array and check for each element if sorted*/
	{
		VectorGet(_vec, i - 1, &first);
		VectorGet(_vec, i, &second);
		if(_func(first, second) < 0)/*check if the previous element is bigger*/
		{
			tmp = second;/*save the element*/ 
			for(j = i ; j > 0 ; --j)/*shift the elements to the right until the element place is found*/
			{
				VectorGet(_vec, j - 1, &first);
				VectorSet(_vec, j, first);
				VectorGet(_vec, j - 2, &first);
				if(j == 1 || _func(first, tmp) >= 0) break;/*break the loop when the place is found by the key compare or when the array is over*/
			}
			
			VectorSet(_vec, j - 1, tmp);/*insert the element*/
		}
	}
	
	return ERR_OK;
}
/*******************
QUICKSORT
*******************/
/**
 * @brief Quick Sort
 * Calls QuickSortFunc to Sort recursively.
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
ADTErr QuickSort(Vector* _vec, KeyCompare _func)
{
	size_t len;
	
	if(NULL == _vec)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	VectorItemsNum(_vec, &len);
	
	return QuickSortFunc(_vec, 0, len - 1, _func);
}
/*******************
MERGESORT
*******************/
/**
 * @brief Merge Sort
 * 		Divide the unsorted list into two sublists, sort each sublist
 * recursively, and then merge the two sublists back into one sorted list
 * Complexity:
 * 		Time  - O(nlogn)
 *		Space - O(n)
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_compFunc: key comparator
 * @return ERR_OK on success
 */
ADTErr MergeSort (Vector* _vec, KeyCompare _func)
{
	size_t len;
	Vector* vecTmp;
	
	if(NULL == _vec)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	VectorItemsNum(_vec, &len);
	vecTmp = SortCreateVector(len);
	
	if(NULL == vecTmp)
	{
		return ERR_ALLOCATION_FAILED;
	}
	
	MergeSortFunc(_vec,  vecTmp, 0, len - 1, _func);
	VectorDestroy(vecTmp);
	
	return ERR_OK;
}
/*******************
COUNTINGSORT
*******************/
/**
 * @brief Counting Sort
 *  Using the knowledge of the value range, count the number of
 * appearences of each value in the unsorted array and then rearrange
 * the values in accending or descending order
 * Complexity:
 * 		Time  - O(n + max), where m is high value of range [0,max]
 *		Space - O(n + max)
 * @param[in-out]	_vector: to be sorted
 * @param[]			_maxValue: the value range
 * @return ERR_OK on success
 */
ADTErr CountingSort (Vector* _vec, int _maxValue)
{
	size_t len;
	int value, i;
	int *tmpArr, *valueList;/*tmpArr- temporary array for the sotrted list. valueList- list of the values*/
	
	if(VectorItemsNum(_vec, &len) != ERR_OK) return ERR_NOT_INITIALIZED;
	
	tmpArr = (int*)malloc(len * sizeof(int));
	if(NULL == tmpArr) return ERR_ALLOCATION_FAILED;

	
	valueList = (int*)calloc((_maxValue + 1) , sizeof(int));
	if(NULL == valueList)
	{
		free(tmpArr);
		return ERR_ALLOCATION_FAILED;
	}
	
	for(i = 0 ; i < len ; ++i)/*the number of repitition of every value in the list*/
	{
		VectorGet(_vec, (size_t)i, &value);
		++valueList[value];
	}
	
	for(i = 1 ; i < _maxValue + 1 ; ++i)/*the cumulative amount of the elment, representing their place in the sort list*/
	{
		valueList[i] += valueList[i - 1];
	}
	
	for(i = len - 1 ; i >= 0 ; --i)/*to keep the sort stability, going over the vector _vec from the end, put every value in his place according to valueList*/
	{
		VectorGet(_vec, (size_t)i, &value);
		tmpArr[valueList[value] - 1] = value;
		--valueList[value];
	}
	
	for(i = 0 ; i < len ; ++i)/*copy the list from temporery array to vector _vec*/
	{
		VectorSet(_vec, (size_t)i, tmpArr[i]);
	}
	
	free(tmpArr);
	free(valueList);
	
	return ERR_OK;
}
/*******************
RADIX_COUNTING_SORT
*******************/

void RadixCountingSort (Vector* _vec, int _maxValue, GetKey _func)
{
	size_t len;
	int value, i;
	int *tmpArr, *valueList;/*tmpArr- temporary array for the sotrted list. valueList- list of the values*/
	
	if(VectorItemsNum(_vec, &len) != ERR_OK) return;
	
	tmpArr = (int*)malloc(len * sizeof(int));
	if(NULL == tmpArr) return;

	
	valueList = (int*)calloc((_maxValue + 1) , sizeof(int));
	if(NULL == valueList)
	{
		free(tmpArr);
		return;
	}
	
	for(i = 0 ; i < len ; ++i)/*the number of repitition of every value in the list acording to his key*/
	{
		VectorGet(_vec, (size_t)i, &value);
		++valueList[_func(value)];
	}
	
	for(i = 1 ; i < _maxValue + 1 ; ++i)/*the cumulative amount of the elment, representing their place in the sort list*/
	{
		valueList[i] += valueList[i - 1];
	}
	
	for(i = len - 1 ; i >= 0 ; --i)/*to keep the sort stability, going over the vector _vec from the end, put every value in his place according to valueList*/
	{
		VectorGet(_vec, (size_t)i, &value);
		tmpArr[valueList[_func(value)] - 1] = value;
		--valueList[_func(value)];
	}
	
	for(i = 0 ; i < len ; ++i)/*copy the list from temporery array to vector _vec*/
	{
		VectorSet(_vec, (size_t)i, tmpArr[i]);
	}
	
	free(tmpArr);
	free(valueList);
	
	return;
}
/*******************
RADIXSORT
*******************/
/**
 * @brief Radix Sort
 * 	Sort the numbers by digits in some base (Radix), using stable counting sort
 * for each digit
 * Complexity:
 * 		Time  - O(d*n), where d is number of digits 
 *		Space - O(n + radix)
 * @param[in-out]	_vector: to be sorted
 * @param[in]		_radix: the calculation base
 * @return ERR_OK on success
 */
ADTErr RadixSort(Vector* _vec, int _radix, int _nDigits)
{
	base = _radix;
	for(dig  = 1 ; dig <= _nDigits ; ++dig)
	{
		RadixCountingSort (_vec, _radix -1, Key);
	}
	return ERR_OK;
}














