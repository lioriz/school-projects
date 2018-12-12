#include "binIO_t.h"
#include "Exception.h"

template<class T> 
bool binIO_t::Write(const T& _val, const size_t& _size)
{
	size_t position, stat;
	
	if(!IsOpen())
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, "file close");
	}
	
	stat = fwrite(&_val, _size, 1, GetFile());
	
	if(stat == 0)
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, "write fail");;
	}
	
	position = ftell(GetFile());	
	
	if(position > GetLen())
	{
		SetLen(position);	
	}
	
	return true;
}


template<class T> 
bool binIO_t::Read(T& _val, const size_t& _size)
{
	size_t stat;
	
	if(!IsOpen())
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::readErr_e, __FILE__, __LINE__, "file close");
	}
	
	stat = fread(&_val, _size, 1, GetFile());
	
	if(stat == 0)
	{
		throw (Exception_t<virtIO_t::FileStatus>(virtIO_t::readErr_e, __FILE__, __LINE__, "read fail"));
	}
	
	return true;
}

/****************************
int
*******************************/
binIO_t& binIO_t::operator<<(const int& _i)
{
	Write(_i, sizeof(int));
	
	return *this;
}

binIO_t& binIO_t::operator>>(int& _i)
{
	Read(_i, sizeof(int));
	
	return *this;
}

/****************************
unsigned int
*******************************/
binIO_t& binIO_t::operator<<(const unsigned int& _i)
{
	Write(_i, sizeof(unsigned int));
	
	return *this;
}

binIO_t& binIO_t::operator>>(unsigned int& _i)
{
	Read(_i, sizeof(unsigned int));
	
	return *this;
}

/****************************
char
*******************************/
binIO_t& binIO_t::operator<<(const char& _c)
{
	Write(_c, sizeof(char));
	
	return *this;
}

binIO_t& binIO_t::operator>>(char& _c)
{
	Read(_c, sizeof(char));
	
	return *this;
}

/****************************
unsigned char
*******************************/
binIO_t& binIO_t::operator<<(const unsigned char& _uc)
{
	Write(_uc, sizeof(unsigned char));
	
	return *this;
}

binIO_t& binIO_t::operator>>(unsigned char& _uc)
{
	Read(_uc, sizeof(unsigned char));
	
	return *this;
}

/****************************
short
*******************************/
binIO_t& binIO_t::operator<<(const short& _s)
{
	Write(_s, sizeof(short));
	
	return *this;
}

binIO_t& binIO_t::operator>>(short& _s)
{
	Read(_s, sizeof(short));
	
	return *this;
}

/****************************
unsigned short
*******************************/
binIO_t& binIO_t::operator<<(const unsigned short& _us)
{
	Write(_us, sizeof(unsigned short));
	
	return *this;
}

binIO_t& binIO_t::operator>>(unsigned short& _us)
{
	Read(_us, sizeof(unsigned short));
	
	return *this;
}

/****************************
long
*******************************/
binIO_t& binIO_t::operator<<(const long& _l)
{
	Write(_l, sizeof(long));
	
	return *this;
}

binIO_t& binIO_t::operator>>(long& _l)
{
	Read(_l, sizeof(long));
	
	return *this;
}

/****************************
unsigned long
*******************************/
binIO_t& binIO_t::operator<<(const unsigned long& _ul)
{
	Write(_ul, sizeof(unsigned long));
	
	return *this;
}

binIO_t& binIO_t::operator>>(unsigned long& _ul)
{
	Read(_ul, sizeof(unsigned long));
	
	return *this;
}

/****************************
float
*******************************/
binIO_t& binIO_t::operator<<(const float& _f)
{
	Write(_f, sizeof(float));
	
	return *this;
}

binIO_t& binIO_t::operator>>(float& _f)
{
	Read(_f, sizeof(float));
	
	return *this;
}

/****************************
double
*******************************/
binIO_t& binIO_t::operator<<(const double& _d)
{
	Write(_d, sizeof(double));
	
	return *this;
}

binIO_t& binIO_t::operator>>(double& _d)
{
	Read(_d, sizeof(double));
	
	return *this;
}

/****************************
void*
*******************************/
binIO_t& binIO_t::operator<<(const void* _v)
{
	if(_v == NULL)
	{
		throw (Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, "void write fail")); 
	}
	
	m_read = false;
	
	m_buf = (void*)_v;
	
	return *this;
}

binIO_t& binIO_t::operator>>(void* _v)
{
	if(_v == NULL)
	{
		throw (Exception_t<virtIO_t::FileStatus>(virtIO_t::readErr_e, __FILE__, __LINE__, "void read fail")); 
	}
	
	m_read = true;
	
	m_buf = _v;
	
	return *this;
}
/****************
operator ,
*****************/
binIO_t& binIO_t::operator,(const size_t& _size)
{
	size_t stat, position;
	
	if(m_buf == NULL)
	{
		throw (Exception_t<virtIO_t::FileStatus>(virtIO_t::bad_access_e, __FILE__, __LINE__, "empty buffer"));
	}
	
	if(!IsOpen())
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, "file close");
	}
	
	if(m_read)
	{
		stat = fread(m_buf, _size, 1, GetFile());
	
		if(stat == 0)
		{
			throw (Exception_t<virtIO_t::FileStatus>(virtIO_t::readErr_e, __FILE__, __LINE__, "read fail"));
		}
	}	
	else
	{
		stat = fwrite(m_buf, _size, 1, GetFile());
	
		if(stat == 0)
		{
			throw Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, "write fail");;
		}
		
		position = ftell(GetFile());	
		
		if(position > GetLen())
		{
			SetLen(position);	
		}
	}
	
	return *this;
}






