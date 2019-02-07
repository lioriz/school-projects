#include "TreeBuilder.h"
#include "Add.h"
#include "Multiple.h"
#include "Subtract.h"
#include "Divide.h"
#include "Power.h"
#include "Number.h"

double Stod(const std::string& num)
{
	double d = 0;
	bool neg = false;
	int i = 0, base = 10, div = base;
	
	if(num[i] == '-')
	{
		neg = true;
		++i;
	}
	
	for( ; num[i] ; ++i)
	{
		if(num[i] == '.')
		{
			++i;
			break;
		}
		
		d *= base;
		d += num[i] - '0';
	}
	
	for( ; num[i] ; ++i)
	{
		d += (num[i] - '0') / div;
		div /= base;
	} 
	
	if(neg)
	{
		d *= -1;
	}
	
	return d;
}

TreeBuilder::TreeBuilder(const std::string& equasion)
: m_equasion(equasion)
{
}

void TreeBuilder::AddNum(double num)
{
	m_expression.push(new Number(num));	
}

void TreeBuilder::AddOp(char op)
{
	if(m_op.size() == 0 && OpComp(op) >= 0)
	{
		m_op.push(op);
	}
	else
	{
		//TODO if '(' / ')'
		char topOp = m_op.top();
		do
		{
			char pop = m_op.top();
			m_op.pop();
			
			switch(pop)
			{
				case ^:
				
				case *:
				case /:
				
				case +:
				case -:
			}
			
		}while(OpComp(topOp))
	}
}

Expression* TreeBuilder::ClearStack()
{

}

Expression* TreeBuilder::Build()
{
	std::string::size_type pos = 0, lastPos = 0;
	std::string num, delimiter = "+-*/^()";
	
	pos = m_equasion.find_first_of(delimiter);
	
	if(pos != std::string::npos && m_equasion[pos] == '-')
	{
		pos = m_equasion.find_first_of(delimiter, 1);
	}
	
	while(pos != std::string::npos)
	{
		num = m_equasion.substr(lastPos, pos - lastPos);
		
		lastPos = pos + 1;

		AddNum(Stod(num));
		AddOp(m_equasion[pos]);
		
		pos = m_equasion.find_first_of(delimiter, lastPos);
	
		if(pos == lastPos && m_equasion[lastPos] != ')')
		{
			pos = m_equasion.find_first_of(delimiter, lastPos + 1);
		}			
	}
	
	return ClearStack();
}
	/*
private:
	const std::string& m_equasion;
	std::stack<Expression*> m_expression;
	std::stack<char> m_op;
*/
