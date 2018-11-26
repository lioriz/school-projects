#ifndef __MAPADTERR_H__
#define __MAPADTERR_H__


typedef enum Map_Result {
	MAP_SUCCESS = 0,
	MAP_UNINITIALIZED_ERROR, 		/**< Uninitialized map error 	*/
	MAP_KEY_NULL_ERROR, 			/**< Key was null 				*/
	MAP_KEY_DUPLICATE_ERROR, 		/**< Duplicate key error 		*/
	MAP_KEY_NOT_FOUND_ERROR, 		/**< Key not found 				*/
	MAP_ALLOCATION_ERROR,			/**< Allocation error 	 		*/
    MAP_MUTEX_ERROR,				/**< Mutex failior	 	 		*/
	MAP_FAIL
} Map_Result;



#endif /*__MAPADTERR_H__*/