#ifndef __ADD_H__
#define __ADD_H__

#include "Expression.h"

class Add: public Expression
{
public:
	virtual ~Add();
	Add(Expression* left, Expression* right);
	double virtual Calc();

private:
	Expression* m_left;
	Expression* m_right;
};

#endif //__ADD_H__
