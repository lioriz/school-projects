#ifndef __POWER_H__
#define __POWER_H__

#include "Expression.h"

class Power: public Expression
{
public:
	virtual ~Power();
	Power(Expression* left, Expression* right);
	double virtual Calc();
private:
	Expression* m_left;
	Expression* m_right;
};

#endif //__POWER_H__
