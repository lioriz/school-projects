#include "asciiIO_t.h"
#include "Exception.h"

template<class T> 
bool asciiIO_t::Write(const T& _val, const string& _description)
{
	int stat;
	size_t position;
	
	if(!IsOpen())
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, "file close");
	}
	
	stat = fprintf(GetFile(), _description.c_str(), _val);
	
	if(stat < 0)
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::writeErr_e, __FILE__, __LINE__, _description);;
	}
	
	position = ftell(GetFile());	
	
	if(position > GetLen())
	{
		SetLen(position);	
	}
	
	return true;
}


template<class T> 
bool asciiIO_t::Read(T& _val, const string& _description)
{
	int stat;
	
	if(!IsOpen())
	{
		throw Exception_t<virtIO_t::FileStatus>(virtIO_t::readErr_e, __FILE__, __LINE__, "file close");
	}
	
	stat = fscanf(GetFile(), _description.c_str(), &_val);
	
	if(stat < 0)
	{
		throw (Exception_t<virtIO_t::FileStatus>(virtIO_t::readErr_e, __FILE__, __LINE__, _description));
	}
	
	return true;
}

/****************************
int
*******************************/
asciiIO_t& asciiIO_t::operator<<(const int& _i)
{
	Write(_i, "%d");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(int& _i)
{
	Read(_i, "%d");
	
	return *this;
}

/****************************
unsigned int
*******************************/
asciiIO_t& asciiIO_t::operator<<(const unsigned int& _i)
{
	Write(_i, "%u");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(unsigned int& _i)
{
	Read(_i, "%u");
	
	return *this;
}

/****************************
char
*******************************/
asciiIO_t& asciiIO_t::operator<<(const char& _c)
{
	Write(_c, "%c");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(char& _c)
{
	Read(_c, "%c");
	
	return *this;
}

/****************************
unsigned char
*******************************/
asciiIO_t& asciiIO_t::operator<<(const unsigned char& _uc)
{
	Write(_uc, "%hhd");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(unsigned char& _uc)
{
	Read(_uc, "%hhd");
	
	return *this;
}

/****************************
short
*******************************/
asciiIO_t& asciiIO_t::operator<<(const short& _s)
{
	Write(_s, "%hd");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(short& _s)
{
	Read(_s, "%hd");
	
	return *this;
}

/****************************
unsigned short
*******************************/
asciiIO_t& asciiIO_t::operator<<(const unsigned short& _us)
{
	Write(_us, "%hu");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(unsigned short& _us)
{
	Read(_us, "%hu");
	
	return *this;
}

/****************************
long
*******************************/
asciiIO_t& asciiIO_t::operator<<(const long& _l)
{
	Write(_l, "%ld");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(long& _l)
{
	Read(_l, "%ld");
	
	return *this;
}

/****************************
unsigned long
*******************************/
asciiIO_t& asciiIO_t::operator<<(const unsigned long& _ul)
{
	Write(_ul, "%lu");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(unsigned long& _ul)
{
	Read(_ul, "%lu");
	
	return *this;
}

/****************************
float
*******************************/
asciiIO_t& asciiIO_t::operator<<(const float& _f)
{
	Write(_f, "%f");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(float& _f)
{
	Read(_f, "%f");
	
	return *this;
}

/****************************
double
*******************************/
asciiIO_t& asciiIO_t::operator<<(const double& _d)
{
	Write(_d, "%f");
	
	return *this;
}

asciiIO_t& asciiIO_t::operator>>(double& _d)
{
	Read(_d, "%f");
	
	return *this;
}








