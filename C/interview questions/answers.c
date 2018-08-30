/***********************************/
1. 

int countOccurChar(char letter, char* str_comper)
{
	int countIdent = 0, i;
	for(i = 0, str_comper[i] != '\0' ; ++ 1)
	{
		if(str_comper[i] == leter)
		{
			++ countIdent;
		}
	}
	return countIdent;
}

int countOccur(char* s1, char* s2)
{
	int i, countChars = 0;
	if(s1 == NULL || s2 == NULL)
	{
		return 0;
	}
	for(i = 0 ; s1[i] != '\0' ; ++i)
	{
		countChars += countOccurChar(s1[i], s2);
	}
	return countChars;
}
/***********************************/
2.

I would look at each cell and check If it identicle to the next cell OR is the two cells around him identicle.
If they are not I would go on to the next cell.  
If they are i would go to the next two cells around untill they are not identicle and Return the string.
/***********************************/
3.

I will make a new veriable "remainder" initialize with zero.
evry iteration I will sum the i cells and the remainder and put in the i cell of the result the %10 of the answer and to the remainder the second %10. 
Until one of the strings is over and then i will add the remainder to the next cell and pass the rest until the end.

a[i] + b[i] + remainder = c
result = c%10
remainder = ((c%10)%10)
/***********************************/
4.

int invert(int x, int p, int n)
{
	int bitInv = 0;
	bitInv ~= bitInv;
	bitInv <<= p;
	bitInv >>= (__CHAR_BIT__ - N);
	bitInv <<= (__CHAR_BIT__ - N -P);
	x ^=bitInv;
	return x;
} 
/***********************************/
5. 

I would built pointer to structure "struct* ptr".
i will subtruct the first from the second and put it in an integer.
int size = (char)(ptr+1) - (char)ptr.
/***********************************/
6.

#define N_PTR 
#define M_NUM

int** arr;
int i;

arr = malloc(N_PTR * sizeof(*int));
arr[0] = malloc(M_NUM * N_PTR * sizeof(int));

for(i = 1 ; i < N_PTR ; ++ i)
{
	arr[i] = arr[0] + i * M_NUM;
}


/***********************************/
7.

void convert(int num, int base)
{
	int i = 0, dig, end;
	char newNum[128];	
	end = log(num, base) + 2
	newNum[end] = '\n';
	end -= 1;
	while(num != 0)
	{
		dig = num % base;
		num /= base;
		newNum[end - i] = "0123456789abcdefghijklmnopqrstuvwxyz"[dig];
		++ i;
	}
	printf("%s", newNum);
}
/***********************************/
9. 
משתנה auto מתקשר ל storage classes, המשתנה תמיד נמצא על הבלוק, על הסטאק ולכן לא יכול להיות מאופס, תשובה 4

/***********************************/
11.

there wil be memory leak because there is no free to the malloc.
/***********************************/
15.

משתנה שהצביע למקום מסויים ב היפ, עשינו פרי להיפ ולאחר מכן לא הכנסנו לשם נאל אז הוא מצביע לכיווןכתובת ששוחרר.
k
/***********************************/
16. 

יש בחוברת צריך לבדוק
k
/***********************************/
/***********************************/
/***********************************/
18.

presedence is the defenition witch operator will be first.
it is posible to change the order and the resoult will be the same.
3*4+5 = 5+3*4

/***********************************/
19.

switch preferable over an if when we have multiple options.
the limits of a switch are
/***********************************/
21. 

when the main is over all the files and memory are relised, 

/***********************************/
22.








