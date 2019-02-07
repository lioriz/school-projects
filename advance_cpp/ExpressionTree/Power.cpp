#include <math.h>

#include "Power.h"

Power::~Power()
{
	delete m_left;
	delete m_right;
}

Power::Power(Expression* left, Expression* right)
: m_left(left)
, m_right(right)
{
}

double Power::Calc()
{
	return pow(m_left->Calc(), m_right->Calc());
}

