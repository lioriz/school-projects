#include <stdio.h>
#include <stdlib.h>
void print(FILE* _fp, size_t _size)
{
	char tmp[500];
	int i;
	for(i = 0 ; i < _size ; ++i)
	{
		fgets(tmp, 500, _fp);
   		printf("%s\n", tmp);
	}
}


void printLines(char* _c, size_t _n)
{
	size_t lineCount = 0;
	long* lines = NULL;
	long lineStart;
	char tmp[500];
	FILE* fp = fopen(_c, "r");
	lines = malloc(_n * sizeof(long));
	if(lines == NULL)
	{
		printf("alocation problem.\n");
		return;
	}
	if(fp == NULL || feof(fp))
	{
		printf("txt file empty or not found.\n");
		return;
	}
	do
	{
			lineStart = ftell(fp);
			fgets(tmp, 500, fp);
			if(feof(fp))
			{
				break;
			}
			lines[lineCount % _n] = lineStart;
			++ lineCount;
	}
	while(!feof(fp));
	if(lineCount < _n)
	{
		fseek(fp, 0, 0);
		print(fp, lineCount);	
	}
	else
	{
		fseek(fp, lines[(lineCount) % _n], 0);
		print(fp, _n);
	}
	free(lines);
	fclose(fp);
}



int main()
{
	char c[] = "exr1.txt";
	printLines(c, 4);

	return 0;
}
