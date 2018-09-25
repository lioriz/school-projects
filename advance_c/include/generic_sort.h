#ifndef __SORT_H__
#define __SORT_H__

/**
 * @brief
 * complexity
 * @...
 * @input/output	_elements - Array of elements
 * @input			_n - Number of elements
 * @input			_elemSize - Sizeof the elements
 * @input			_less - Pointer to key function
 * @return 			0 on success, otherwise error code
 */  
int Sort(void* _elements, size_t _n, size_t _elemSize, int(*_less)(const void*, const void*));

#endif /* __SORT_H__ */
 
