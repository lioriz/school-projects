#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "Sorting.h"
#define AVERAGE(A, B) (((A) + (B)) / 2)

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
ADTErr MergeSortFunc (Vector* _vecFrom, Vector* _vecTo, int _from, int _to, KeyCompare _func)
{
	if((_to - from) < 1) return ERR_OK;
	
	MergeSortFunc (_vecFrom, _vecTo, _from, AVERAGE(_from, _to), _func);/*left side*/
	MergeSortFunc (_vecFrom, _vecTo, AVERAGE(_from, _to) + 1, _to, _func);/*right side*/
	
	MargeVecFunc(_vecFrom, _vecTo, _from, _to, _func);
	
	_vecFrom->m_items = _vecTo->m_items;
	
	return ERR_OK;
}
/*******************
INSERT_VAL
*******************/
void insertVal(Vector* _vec, int* _vecIndex, int* _fromIndex, int* _fromLen, int _fromVal)
{ 
	VectorSet(_vec, _vecIndex, _fromVal);
	++*_vecIndex;
	++*_fromIndex;
	--*_fromLen;
}
/*******************
MERGE_VEC_FUNC
*******************/
void MargeVecFunc(Vector* _vecFrom, Vector* _vecTo, int _from, int _to, _func)
{
	int leftVal, rightVal, leftLen, rightLen, leftIndex, rightIndex, toIndex; 
	
	leftLen = AVERAGE(_from, _to) - _from + 1;
	rightLen = _to - AVERAGE(_from, _to);
	
	leftIndex = _from;
	rightIndex = AVERAGE(_from, _to) + 1;
	toIndex = _from;
	
	while(leftLen == 0 && rightLen == 0)
	{
		VectorGet(_vecFrom, leftIndex, &leftVal);
		VectorGet(_vecFrom, rightIndex, &rightVal);
		if(leftLen > 0 && rightLen > 0)
		{
			if(leftVal < rightVal)
			{
				insertVal(_vecTo, &toIndex, &leftIndex, &leftLen, leftVal);
			}
			else
			{
				VectorSet(_vecTo, toIndex, rightVal);
				++toIndex;
				++rightIndex;
				--rightLen;
			}
		}
		if(leftVal < rightVal)
			{
				VectorSet(_vecTo, toIndex, leftVal);
				++toIndex;
				++leftIndex;
				--leftLen;
			}
	}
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
ADTErr MergeSort (Vector* _vec, KeyCompare _func);




