#include "Multiple.h"

Multiple::~Multiple()
{
	delete m_left;
	delete m_right;
}

Multiple::Multiple(Expression* left, Expression* right)
: m_left(left)
, m_right(right)
{
}

double Multiple::Calc()
{
	return m_left->Calc() * m_right->Calc(); 
}

