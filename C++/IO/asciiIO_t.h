#ifndef __ASCIIIO_H__
#define __ASCIIIO_H__

#include "virtIO_t.h"

class asciiIO_t: public virtIO_t
{
	public:
	
		~asciiIO_t(){}
		asciiIO_t(): virtIO_t() {}
		asciiIO_t(string _path, Mode _mode): virtIO_t(_path, _mode) {}
		
		virtual asciiIO_t& operator<<(const int& 			_i);
		virtual asciiIO_t& operator<<(const unsigned int& 	_ui);
		virtual asciiIO_t& operator<<(const char&			_c);
		virtual asciiIO_t& operator<<(const unsigned char&	_uc);
		virtual asciiIO_t& operator<<(const short&			_s);
		virtual asciiIO_t& operator<<(const unsigned short&	_us);
		virtual asciiIO_t& operator<<(const long& 			_l);
		virtual asciiIO_t& operator<<(const unsigned long&	_ul);
		virtual asciiIO_t& operator<<(const float&			_f);
		virtual asciiIO_t& operator<<(const double& 		_d);

		virtual asciiIO_t& operator>>(int& 					_i);
		virtual asciiIO_t& operator>>(unsigned int& 		_ui);
		virtual asciiIO_t& operator>>(char& 				_c);
		virtual asciiIO_t& operator>>(unsigned char&		_uc);
		virtual asciiIO_t& operator>>(short&				_s);
		virtual asciiIO_t& operator>>(unsigned short& 		_us);
		virtual asciiIO_t& operator>>(long& 				_l);
		virtual asciiIO_t& operator>>(unsigned long&		_ul);
		virtual asciiIO_t& operator>>(float&				_f);
		virtual asciiIO_t& operator>>(double& 				_d);
/*
*/		

		
	private:
	
		template<class T> 
		bool Write(const T& _val, const string& _description);
		
		template<class T> 
		bool Read(T& _val, const string& _description);
		
		
		asciiIO_t(const asciiIO_t& _ascii);
		asciiIO_t& operator=(const asciiIO_t& _ascii);
		
		
};


#endif /*__ASCIIIO_H__*/
