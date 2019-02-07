#include "Subtract.h"

Subtract::~Subtract()
{
	delete m_left;
	delete m_right;
}

Subtract::Subtract(Expression* left, Expression* right)
: m_left(left)
, m_right(right)
{
}

double Subtract::Calc()
{
	return m_left->Calc() - m_right->Calc();
}

