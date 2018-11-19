/*writing the function printf*/

#include <stdio.h>
#include <string.h>
#include <stdarg.h>

void enterTxt(char* copy, int* i_copy, char* txt_out, int* i_txt_out)/*TODO add multiple function*/
{
	char* token;
	int step;
	if(*(copy + *i_copy) != '%')
	{
		token = strtok(copy + *i_copy, "%");
		step = sprintf(txt_out + *i_txt_out, "%s", token);
		*i_copy += step;
		*i_txt_out += step;
	}
	*i_copy += 2;
}

void vargPrint(const char* txt, ...)
{
	int i_txt_out = 0, i_copy = 0, step;
	char txt_out[1024] = {0}, copy[1024], *token, *ptr;
	
	int nextParmInt;
	char* nextParmString;
	double nextParmDbl;
	
	va_list args;
	va_start(args, txt);

	strcpy(copy, txt);
	ptr = copy;
	while(*ptr != '\0')
	{
		ptr = strchr(ptr, '%');
		if(ptr == NULL)
		{
			token = strtok(copy + i_copy, "\0");
			sprintf(txt_out + i_txt_out, "%s", token);
			break;
		}
		ptr += 1;
		if (*ptr == 'd')
		{
			enterTxt(copy, &i_copy, txt_out, &i_txt_out);
			nextParmInt = va_arg(args, int);
			i_txt_out += sprintf(txt_out + i_txt_out, "%d", nextParmInt);
		}
		else if (*ptr == 's')
		{
			enterTxt(copy, &i_copy, txt_out, &i_txt_out);
			nextParmString = va_arg(args, char*);
			i_txt_out += sprintf(txt_out + i_txt_out, "%s", nextParmString);
		}
		else if (*ptr == 'f')
		{
		
			enterTxt(copy, &i_copy, txt_out, &i_txt_out);
			nextParmDbl = va_arg(args, double);
			i_txt_out += sprintf(txt_out + i_txt_out, "%f", nextParmDbl);
		}
		else if (*ptr == '%')
		{
			enterTxt(copy, &i_copy, txt_out, &i_txt_out);
			i_txt_out += sprintf(txt_out + i_txt_out, "%s", "%%");
		}
		else
		{
			puts("invalid input\n");			
			return;
		}
		ptr += 1;
	}
	puts(txt_out);
	va_end (args);
}

int main()
{
	char str[] = "%s my name is %s%s, my age is %d, %%%%, my hight is %f, %% I leave in tel aviv.";

	vargPrint(str, "Hi" ,"Lior"," Izrael", 30, 1.82);

	return 0;	
}















