#include "Divide.h"

Divide::~Divide()
{
	delete m_left;
	delete m_right;
}

Divide::Divide(Expression* left, Expression* right)
: m_left(left)
, m_right(right)
{
}

double Divide::Calc()
{
	if(m_right->Calc() == 0)
	{
		throw ExpressionException;
	}
	
	return m_left->Calc() / m_right->Calc(); 
}

