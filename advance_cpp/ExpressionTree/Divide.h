#ifndef __DIVIDE_H__
#define __DIVIDE_H__

#include "Expression.h"

class Divide: public Expression
{
public:
	virtual ~Divide();
	Divide(Expression* left, Expression* right);
	double virtual Calc();
private:
	Expression* m_left;
	Expression* m_right;
};

#endif //__DIVIDE_H__
