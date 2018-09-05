/*******************************************************************************/
/**  Author:klara levi (Improved by Dudi Kahana)					 	      **/
/**  creation date: 21.05.11							   					  **/
/**  Desctiption: Sorting Algorithems										  **/
/*******************************************************************************/
#ifndef __SORTUNG_H__
#define __SORTUNG_H__

#include <stddef.h>
#include "ADTDefs.h"

typedef int (*GetKey) (void* _data);
/* given function from the user - return the key (only for int)*/

void Q_S(int* x,int first,int last);

/*
// Bubble Sort - works by repeatedly stepping through the list to be sorted,
// comparing each pair of adjacent items and swapping them if they are in the wrong order.
// Complexity: for sorted array - O(n). for random array - O(n^2).*/
ADTErr BubbleSort (int* _arr, size_t _len);

/*
//Shake Sort - The algorithm differs from bubble sort in that it sorts
//in both directions on each pass through the list.
//shaking sort is better than babble sort becouse of the option to move objects backwords.
//ex, {5,4,3,2,1} - bubble sort (4 passes) shake sort (only 2)
//for sorted array - O(n)
//for random array - O(n^2)
//shake sort is 2 times better than bubble sort-*/
ADTErr ShakeSort  (int* _arr, size_t _len);

/*//Insertion Sort- a comparison sort in which the sorted array (or list) is built one entry at a time
//the insertion sort is better than bubble sort becouse if given a almost sorted array-
//the insertion sort will have much less operations than bubble sort:
//ex, {2,3,4,5,1} - bubble sort (5 comparison) shake sort (only one)
//for sorted array - O(n)
//for random array - O(n^2)*/
ADTErr InsertionSort (int* _arr, size_t _len);
/*
typedef enum{
    DECREASE=-1,  //sort from the largest object to the smallest
    INCREASE=1 //sort from the smallest object to the largest
}SortType_t;
*/

/*//Quicksort first divides a large list into two smaller sub-lists: the low elements and the high elements.
//Quicksort can then recursively sort the sub-lists.
// Complexity: for sorted array - O(n^2). for random array - O(nlogn).*/
ADTErr QuickSort(int* _arr, size_t _len);
/*
ADTErr MergeSort (Vector* _vec,compFunc _func);
//Merge Sort- Dividing the unsorted list into two sublists, Sorting each sublist recursively
//and merge the two sublists back into one sorted list
//complecity of time - O(nlogn)
//complecity of place - O(n)


ADTErr CountingSort (Vector* _vec,GetKey _func,int _maxValue);
//the sort is refered to positive integers from 0 to _maxValue  -  nItems <-> maxValue
//Counting Sort - a collection of objects according to keys that are small integers
//complecity of time - O(nItems + maxValue)
//complecity of place - O(n)

ADTErr RadixSort (Vector* _vec,GetKey _func,int _nDigits);
//Radix Sort - sorts data with integer keys by splitting its key into individual digits
//complecity of time - O(n)
//complecity of place - O(n)
*/
#endif /* __SORTUNG_H__*/















