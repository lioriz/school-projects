#include "Complex.h"


int main()
{
	Complex<double> comp1(1.0, 1.0);
	Complex<double> comp2(2.0, 2.0);
	Complex<double> tmp;
	double abs;
	Complex<double> f = 5.0;

	tmp = comp1 + comp2;	
	std::cout<<tmp<<std::endl;
	
	tmp = comp1 - comp2;	
	std::cout<<tmp<<std::endl;
	
	tmp = comp1 * comp2;	
	std::cout<<tmp<<std::endl;
	
	tmp = comp1 / comp2;	
	std::cout<<tmp<<std::endl;
	
	abs = comp1.Abs();
	std::cout<<abs<<std::endl;
	
	tmp = comp1.Norm();	
	std::cout<<tmp<<std::endl;
	
	tmp = 10.0 + comp1;	
	std::cout<<tmp<<std::endl;
	
	tmp = comp1 + 10.0;	
	std::cout<<tmp<<std::endl;
	tmp = comp1 - 10;	
	std::cout<<tmp<<std::endl;
	
	tmp = comp1 * 10;	
	std::cout<<tmp<<std::endl;
	
	tmp = comp1 / 10;	
	std::cout<<tmp<<std::endl;
/*
*/	
	
	return 0;
}
