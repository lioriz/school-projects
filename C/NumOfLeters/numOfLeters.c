#include <stdio.h>
#include <ctype.h>

void countLet(char* c)
{
	char arr[2 * ('z' - 'a')] = {0};
	int i;
	FILE* fp = fopen(c, "r");
	i = fgetc(fp);
	while(!feof(fp))
	{
		if(islower(i))
		{
			++ arr[i-'a'];
		}
		else if(isupper(i))
		{
			++ arr[i - 'A' + ('z' - 'a')];
		}
		i = fgetc(fp);
	}
	for(i = 0 ; i <  ('z' - 'a') ; ++ i)
	{
		if(arr[i])
		{
			printf("%c    %d\n", i + 'a', arr[i]);
		}
		if(arr[i + ('z' - 'a')])
		{
			printf("%c    %d\n", i + 'A', arr[i + ('z' - 'a')]);
		}
	}
	fclose(fp);
}



int main()
{
	char c[] = "exr1.txt";
	countLet(c);

	return 0;
}
