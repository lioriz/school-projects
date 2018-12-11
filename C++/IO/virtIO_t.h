#ifndef __VIRTIO_H__
#define __VIRTIO_H__

#include <stdio.h>
#include <iostream>
#include <string>

using namespace std; 

typedef unsigned long size_t;

typedef enum
{
		ok_e, 
		cant_open_file_e,
		cant_close_file_e, 
		bad_access_e,
		writeErr_e,
       	readErr_e
} FileStatus;

class virtIO_t
{
	public:
	
		virtIO_t();
		virtIO_t(string _path, string _mode);
	
		virtual virtIO_t& operator<<(int 			_i)  = 0;
		virtual virtIO_t& operator<<(unsigned int 	_ui) = 0;
		virtual virtIO_t& operator<<(char 			_c)  = 0;
		virtual virtIO_t& operator<<(unsigned char 	_uc) = 0;
		virtual virtIO_t& operator<<(short 			_s)  = 0;
		virtual virtIO_t& operator<<(unsigned short _us) = 0;
		virtual virtIO_t& operator<<(long 			_l)  = 0;
		virtual virtIO_t& operator<<(unsigned long 	_ul) = 0;
		virtual virtIO_t& operator<<(float 			_f)  = 0;
		virtual virtIO_t& operator<<(double 		_d)  = 0;

		virtual virtIO_t& operator>>(int 			_i)  = 0;
		virtual virtIO_t& operator>>(unsigned int 	_ui) = 0;
		virtual virtIO_t& operator>>(char 			_c)  = 0;
		virtual virtIO_t& operator>>(unsigned char 	_uc) = 0;
		virtual virtIO_t& operator>>(short 			_s)  = 0;
		virtual virtIO_t& operator>>(unsigned short _us) = 0;
		virtual virtIO_t& operator>>(long 			_l)  = 0;
		virtual virtIO_t& operator>>(unsigned long 	_ul) = 0;
		virtual virtIO_t& operator>>(float 			_f)  = 0;
		virtual virtIO_t& operator>>(double 		_d)  = 0;

		const string& 	GetPath() 		const {return m_path;}
		const string& 	GetMode() 		const {return m_mode;}
		size_t 			GetLen()		const {return m_len;}
		FileStatus 		GetStatus()		const {return m_stat;}
		FileStatus 		SetPosition(size_t _pos);
		bool 			SetPath(const string& _path);
		bool 			SetMode(const string& _mode);
		FileStatus 		OpenFile();
		FileStatus 		CloseFile();
		bool			IsOpen() const {return m_open;}  
		
	protected:
	
		void 			SetStatus(FileStatus _stat) {m_stat = _stat;}
		void 			SetLen(size_t _len) {m_len = _len;}
		FILE*			GetFile()		const {return m_file;}
		~virtIO_t();
		
	private:
	
		FILE* 		m_file;
		bool 		m_open;
		string 		m_path;
		string 		m_mode;
		size_t 		m_len;
		FileStatus 	m_stat;
		
		
		

};




#endif /*__VIRTIO_H__*/
