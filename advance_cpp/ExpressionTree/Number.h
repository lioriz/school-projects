#ifndef __NUMBER_H__
#define __NUMBER_H__

#include "Expression.h"

class Number: public Expression
{
public:
	Number(double val);
	double virtual Calc();
private:
	double m_val;
};

#endif //__NUMBER_H__
