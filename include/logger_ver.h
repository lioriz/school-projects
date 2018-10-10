#ifndef __LOGGER_VER_H__
#define __LOGGER_VER_H__

#include <stdio.h> /*FILE*/

typedef enum 
{
	LOG_TRACE = 0,
	LOG_DEGUG,
	LOG_INFO,
	LOG_WARNING,
	LOG_ERROR,
	LOG_CRITICAL,
	LOG_SEVERE,
	LOG_FATAL,
	LOG_NONE,
	LOG_NUM

}LogLevels;

typedef struct 
{
	size_t m_magic;
	char* m_config;
	FILE* m_logFile;
	LogLevels m_level;
}Logger;

extern Logger g_logger;

#endif /*__LOGGER_VER_H__*/