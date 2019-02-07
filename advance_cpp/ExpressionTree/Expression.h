#ifndef __EXPRESSION_H__
#define __EXPRESSION_H__

#include <exception>
								  
class ExpressionException: public std::exception
{
public:
private:
};

class Expression
{
public:
	virtual ~Expression() = 0;
	virtual double Calc() = 0;  
};

#endif //__EXPRESSION_H__
