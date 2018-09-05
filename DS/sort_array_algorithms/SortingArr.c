#include <stdio.h>

#include "SortingArr.h"

typedef enum{
	UNSORTED = 0, 
	SORTED 
}Status;

/*******************
SWAP
*******************/

void Swap(int* _num1, int* _num2)
{
	int tmp;
	tmp = *_num1;
	*_num1 = *_num2;
	*_num2 = tmp;
}
/*******************
BIGGEST_TO_END
*******************/

Status BiggestToEnd(int* _arr, int _from, int _to)
{
	Status isSorted = SORTED;
	int i;
	for(i = _from ; i < _to ; ++i)
	{
		if(_arr[i - 1] > _arr[i])/*check if the previous element is bigger, if it is swap and flag that it is unsorted*/
		{
			Swap(&_arr[i], &_arr[i - 1]);
			isSorted = UNSORTED;
		}
	}
	return isSorted;
}
/*******************
SMALLEST_TO_BEGINNING
*******************/

Status SmallestToBeginning(int* _arr, int _from, int _to)
{
	Status isSorted = SORTED;
	int i;
	for(i = _from ; i > _to ; --i)
	{
		if(_arr[i - 1] > _arr[i])/*check if the previous element is bigger, if it is swap and flag that it is unsorted*/
		{
			Swap(&_arr[i], &_arr[i - 1]);
			isSorted = UNSORTED;
		}
	}
	return isSorted;
}
/*******************
BUBBLESORT
*******************/
/*
// Bubble Sort - works by repeatedly stepping through the list to be sorted,
// comparing each pair of adjacent items and swapping them if they are in the wrong order.
// Complexity: for sorted array - O(n). for random array - O(n^2).*/

ADTErr BubbleSort (int* _arr, size_t _len)
{
	int i; 
	Status isSorted = SORTED;
	
	if(NULL == _arr)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	for(i = 0 ; i < _len ; ++i) /*giong over the array and check for each element if sorted*/
	{
		isSorted = BiggestToEnd(_arr, 1, (int)(_len - i));/*giong over the array, swap the biggest element to the end*/
		if(isSorted == SORTED) break;
	}
	
	return ERR_OK;
}
/*******************
SHAKESORT
*******************/
/*
//Shake Sort - The algorithm differs from bubble sort in that it sorts
//in both directions on each pass through the list.
//shaking sort is better than babble sort becouse of the option to move objects backwords.
//ex, {5,4,3,2,1} - bubble sort (4 passes) shake sort (only 2)
//for sorted array - O(n)
//for random array - O(n^2)
//shake sort is 2 times better than bubble sort-*/

ADTErr ShakeSort  (int* _arr, size_t _len)
{
	int i; 
	Status isSorted = SORTED;
	
	if(NULL == _arr)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	for(i = 0 ; i < _len ; ++i) /*giong over the array and check for each element if sorted*/
	{
		isSorted = BiggestToEnd(_arr, (i + 1), (int)(_len - i));/*giong over the array, swap the biggest element to the end*/
		if(isSorted == SORTED) break;
				
		isSorted = SmallestToBeginning(_arr, (int)(_len - 1 - i), i);/*giong over the array, swap the smallest element to the begining*/
		if(isSorted == SORTED) break;
	}
	
	return ERR_OK;
}
/*******************
INSERTIONSORT
*******************/
/*
//Insertion Sort- a comparison sort in which the sorted array (or list) is built one entry at a time
//the insertion sort is better than bubble sort becouse if given a almost sorted array-
//the insertion sort will have much less operations than bubble sort:
//ex, {2,3,4,5,1} - bubble sort (5 comparison) shake sort (only one)
//for sorted array - O(n)
//for random array - O(n^2)*/

ADTErr InsertionSort (int* _arr, size_t _len)
{
	int i, j, tmp; 
	
	if(NULL == _arr)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	for(i = 1 ; i < _len ; ++i)/*giong over the array and check for each element if sorted*/
	{
		if(_arr[i] < _arr[i - 1])/*check if the previous element is bigger*/
		{
			tmp = _arr[i];/*save the element*/ 
			for(j = i ; j > 0 ; --j)/*shift the elements to the right until the element place is found*/
			{
				_arr[j] = _arr[j - 1];
				if(j == 1 || _arr[j - 2] < tmp) break;
			}
			
			_arr[j - 1] = tmp;/*insert the element*/
		}
	}
	
	return ERR_OK;
}
/*//Quicksort first divides a large list into two smaller sub-lists: the low elements and the high elements.
//Quicksort can then recursively sort the sub-lists.
// Complexity: for sorted array - O(n^2). for random array - O(nlogn).*/
ADTErr QuickSort(int* _arr, size_t _len)
{
	int iLeft = 0, iPiv = _len - 1, tmp;/*iLeft -> index that point on the elements on the left side, iPiv -> index that point on the pivot on the right side*/ 
	
	if(NULL == _arr)
	{
		return ERR_NOT_INITIALIZED;
	}
	
	if(_len == 0) return ERR_OK;/*stop condition when the length of the array is zero*/
	
	while(iLeft != iPiv)/*break the loop when the indexes are equal*/
	{
		if(_arr[iLeft] <= _arr[iPiv])/*if the element pointed by iLeft is smaller or eqhel to the pivot advence iLeft*/
		{
			++iLeft;
			continue;
		}
		tmp = _arr[iPiv];/*three elements swap*/
		_arr[iPiv] = _arr[iLeft];
		_arr[iLeft] = _arr[iPiv - 1];
		_arr[iPiv - 1] = tmp;
		--iPiv;
	}
	
	QuickSort(_arr, iPiv);/*quick sort for the left side*/
	QuickSort(_arr + iPiv + 1, _len - iPiv - 1);/*quick sort for the right side*/
	
	return ERR_OK;
}








