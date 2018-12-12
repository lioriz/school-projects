#ifndef __BINIO_H__
#define __BINIO_H__

#include "virtIO_t.h"

class binIO_t: public virtIO_t
{
	public:
	
		~binIO_t(){}
		binIO_t(): virtIO_t(), m_buf(NULL) {}
		binIO_t(string _path, Mode _mode): virtIO_t(_path, _mode), m_buf(NULL) {}
		
		virtual binIO_t& operator<<(const int& 				_i);
		virtual binIO_t& operator<<(const unsigned int&		_ui);
		virtual binIO_t& operator<<(const char&				_c);
		virtual binIO_t& operator<<(const unsigned char&	_uc);
		virtual binIO_t& operator<<(const short&			_s);
		virtual binIO_t& operator<<(const unsigned short&	_us);
		virtual binIO_t& operator<<(const long& 			_l);
		virtual binIO_t& operator<<(const unsigned long&	_ul);
		virtual binIO_t& operator<<(const float&			_f);
		virtual binIO_t& operator<<(const double& 			_d);

		virtual binIO_t& operator>>(int& 					_i);
		virtual binIO_t& operator>>(unsigned int& 			_ui);
		virtual binIO_t& operator>>(char& 					_c);
		virtual binIO_t& operator>>(unsigned char&			_uc);
		virtual binIO_t& operator>>(short&					_s);
		virtual binIO_t& operator>>(unsigned short& 		_us);
		virtual binIO_t& operator>>(long& 					_l);
		virtual binIO_t& operator>>(unsigned long&			_ul);
		virtual binIO_t& operator>>(float&					_f);
		virtual binIO_t& operator>>(double& 				_d);
		
		virtual binIO_t& operator<<(const void*				_v);
		virtual binIO_t& operator>>(void* 					_v);
		
		virtual binIO_t& operator,(const size_t&			_size);
/*
*/		

		
	private:
	
		bool m_read;
		void* m_buf;
	
		template<class T> 
		bool Write(const T& _val, const size_t& _size);
		
		template<class T> 
		bool Read(T& _val, const size_t& _size);
		
		
		binIO_t(const binIO_t& _bin);
		binIO_t& operator=(const binIO_t& _bin);
		
		
};


#endif /*__BINIO_H__*/
