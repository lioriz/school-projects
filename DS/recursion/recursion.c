#include <stdio.h>
#include <ctype.h>

/***********/
/*swap*/
/***********/
void swap(char* _a, char* _b)
{
	char tmp = *_a;
	
	*_a = *_b;
	*_b = tmp;
}

/***********/
/*gcd*/
/***********/
int gcd(int _n1, int _n2)
{
	int res;
	if(_n1 == _n2)
	{
		return _n1;
	}
	else if(_n1 > _n2)
	{
		res = gcd(_n2, _n1 - _n2);
	}
	else if(_n1 < _n2)
	{
		res = gcd(_n1, _n2 - _n1);
	}
	return res;
}

/***********/
/*digSum*/
/***********/

int digSum(int _num)
{
	if(_num == 0)
	{
		return 0;
	}
	return ( (_num % 10) + digSum( _num / 10) );
}

/***********/
/*capital*/
/***********/
char capital(char* _arr)
{
	char cap;
	if(isupper(*_arr) || *_arr == '\0')
	{
		cap = (*_arr);
	}	
	return  capital(_arr + 1);
}

/***********/
/*base*/
/***********/
void base(int _num, int _base)
{
	if(_num == 0)
	{
		return;
	}
	base(_num / _base, _base);
	printf("%d\n", _num % _base);
	return;
}

/***********/
/*revers*/
/***********/
void revers(char* _arr, int _end)
{
	if(*_arr == '\0')
	{
		revers(_arr - 1, _end * -1);
		return;
	}	
	if(_end < -1)
	{
		swap(_arr, _arr + _end + 1);
		if(_end + 2 == 0)
		{
			revers(_arr - 1, -1)
		}
		else
		{
			revers(_arr - 1, _end + 2);
		} 
	}
	else if(_end > -1)
	{
	revers(_arr + 1, _end + 1);
	}
	return;	
}

int main()
{
	int num;
	char a, str[] = "1234567";
	
	printf("\nGCD\n");
	num = gcd(36, 78);
	printf("%d\n", num);
	
	printf("\nDIG_SUM\n");
	num = digSum(1234);
	printf("%d\n", num);
	
	printf("\nCAPITAL\n");
	a = capital("lioR");
	printf("%c\n", a);
	
	printf("\nBASE\n");
	base(54, 2);
	
	printf("\nREVERS\n");
	revers(str, 0);
	printf("%s\n", str);
	
	return 0;
}
