#include "asciiIO_t.h"

template<class T> 
void asciiIO_t::PrintFunc<T>(const T& _type, const string& _description)
{
	int stat;
	size_t position;
	
	stat = fprintf(GetFile(), _description.c_str(), _type);
	
	if(stat < 0)
	{
		throw writeErr_e;	
	}
	
	position = ftell(GetFile());
	
	if(position > GetLen())
	{
		SetLen(position);	
	}
}



virtIO_t& asciiIO_t::operator<<(int _i)
{
	if(!IsOpen())
	{
		throw writeErr_e;
	}
	
	PrintFunc<int>(_i, "%d");
	
	return *this;
}
