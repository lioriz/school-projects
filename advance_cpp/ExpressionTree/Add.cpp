#include "Add.h"

Add::~Add()
{
	delete m_left;
	delete m_right;
}

Add::Add(Expression* left, Expression* right)
: m_left(left)
, m_right(right)
{
}

double Add::Calc()
{
	return m_left->Calc() + m_right->Calc(); 
}

