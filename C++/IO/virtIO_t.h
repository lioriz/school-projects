#define

#include <stdio.h>
#include <iostream>
#include <string>

using namespace std; 

typedef unsigned long size_t;

typedef enum
{
		ok_e, 
		cant_open_file_e, 
		bad_access_e,
		writeErr_e,
       	readErr_e
} FileStatus;

class virtIO_t
{
	public:
	
		virtIO();
		virtIO(string _name, string _mode);
	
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
		size_t SetPosition(size_t _pos);
		
	protected:
	
		~virtIO();
		
		const string& SetPath(const string& _path);
		const string& SetMode(const string& _mode);
		
		
	
	private:
	
		FILE* 		m_file;
		bool 		m_open;
		string 		m_path;
		string 		m_mode;
		size_t 		m_len;
		FileStatus 	m_stat;
		

};
