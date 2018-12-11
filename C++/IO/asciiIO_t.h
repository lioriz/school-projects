#ifndef __ASCIIIO_H__
#define __ASCIIIO_H__

#include "virtIO_t.h"

class asciiIO_t: public virtIO_t
{
	public:
		
		virtual virtIO_t& operator<<(int 			_i);
		virtual virtIO_t& operator<<(unsigned int 	_ui);
		virtual virtIO_t& operator<<(char 			_c);
		virtual virtIO_t& operator<<(unsigned char 	_uc);
		virtual virtIO_t& operator<<(short 			_s);
		virtual virtIO_t& operator<<(unsigned short _us);
		virtual virtIO_t& operator<<(long 			_l);
		virtual virtIO_t& operator<<(unsigned long 	_ul);
		virtual virtIO_t& operator<<(float 			_f);
		virtual virtIO_t& operator<<(double 		_d);

		virtual virtIO_t& operator>>(int 			_i);
		virtual virtIO_t& operator>>(unsigned int 	_ui);
		virtual virtIO_t& operator>>(char 			_c);
		virtual virtIO_t& operator>>(unsigned char 	_uc);
		virtual virtIO_t& operator>>(short 			_s);
		virtual virtIO_t& operator>>(unsigned short _us);
		virtual virtIO_t& operator>>(long 			_l);
		virtual virtIO_t& operator>>(unsigned long 	_ul);
		virtual virtIO_t& operator>>(float 			_f);
		virtual virtIO_t& operator>>(double 		_d);
		
		template<class T> 
		void PrintFunc(const T& _type, const string& _description);

		
	private:
	
		
};


#endif /*__ASCIIIO_H__*/
