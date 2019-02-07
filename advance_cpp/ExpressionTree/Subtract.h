#ifndef __SUBTRACT_H__
#define __SUBTRACT_H__

#include "Expression.h"

class Subtract: public Expression
{
public:
	virtual ~Subtract();
	Subtract(Expression* left, Expression* right);
	double virtual Calc();
private:
	Expression* m_left;
	Expression* m_right;
};

#endif //__SUBTRACT_H__
