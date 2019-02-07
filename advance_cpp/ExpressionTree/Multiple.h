#ifndef __MULTIPLE_H__
#define __MULTIPLE_H__

#include "Expression.h"

class Multiple: public Expression
{
public:
	virtual ~Multiple();
	Multiple(Expression* left, Expression* right);
	double virtual Calc();
private:
	Expression* m_left;
	Expression* m_right;
};

#endif //__MULTIPLE_H__
