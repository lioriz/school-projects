#ifndef __VIRTIO_H__
#define __VIRTIO_H__

#include <stdio.h>
#include <iostream>
#include <string>

using namespace std; 

typedef unsigned long size_t;


class virtIO_t
{
	public:
	
		typedef enum
		{
				ok_e, 
				cant_open_file_e,
				cant_close_file_e, 
				bad_access_e,
				writeErr_e,
			   	readErr_e
		} FileStatus;
		
		typedef enum
		{
				READ,
				WRITE,
				READ_WRITE,
				NO_MODE
		} Mode;
	
	
		virtIO_t();
		virtIO_t(string _path, Mode _mode);
	
		virtual virtIO_t& operator<<(const int& 			_i)  = 0;
		virtual virtIO_t& operator<<(const unsigned int& 	_ui) = 0;
		virtual virtIO_t& operator<<(const char&			_c)  = 0;
		virtual virtIO_t& operator<<(const unsigned char&	_uc) = 0;
		virtual virtIO_t& operator<<(const short&			_s)  = 0;
		virtual virtIO_t& operator<<(const unsigned short& 	_us) = 0;
		virtual virtIO_t& operator<<(const long& 			_l)  = 0;
		virtual virtIO_t& operator<<(const unsigned long&	_ul) = 0;
		virtual virtIO_t& operator<<(const float&			_f)  = 0;
		virtual virtIO_t& operator<<(const double& 			_d)  = 0;

 		virtual virtIO_t& operator>>(int& 				_i)  = 0;
		virtual virtIO_t& operator>>(unsigned int& 		_ui) = 0;
		virtual virtIO_t& operator>>(char& 				_c)  = 0;
		virtual virtIO_t& operator>>(unsigned char&		_uc) = 0;
		virtual virtIO_t& operator>>(short&				_s)  = 0;
		virtual virtIO_t& operator>>(unsigned short& 	_us) = 0;
		virtual virtIO_t& operator>>(long& 				_l)  = 0;
		virtual virtIO_t& operator>>(unsigned long&		_ul) = 0;
		virtual virtIO_t& operator>>(float&				_f)  = 0;
		virtual virtIO_t& operator>>(double& 			_d)  = 0;

		const string& 	GetPath() 		const {return m_path;}
		Mode		 	GetMode() 		const {return m_mode;}
		size_t 			GetLen()		const {return m_len;}
		
		FileStatus 		SetPosition(size_t _pos);
		void 			SetPath(const string& _path) {m_path = _path;}
		void 			SetMode(Mode _mode) {m_mode = _mode;}
		
		FileStatus 		OpenFile();
		FileStatus 		CloseFile();
		
		bool			IsOpen() const {return m_open;}  
		
	protected:
	
		void 			SetLen(size_t _len) {m_len = _len;}
		FILE*			GetFile()		const {return m_file;}
		~virtIO_t();
		
	private:
	
		FILE* 		m_file;
		bool 		m_open;
		string 		m_path;
		Mode 		m_mode;
		size_t 		m_len;
		
		virtIO_t(const virtIO_t& _virt);
		virtIO_t& operator=(const virtIO_t& _virt);
		
};




#endif /*__VIRTIO_H__*/
