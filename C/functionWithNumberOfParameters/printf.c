/*writing the function printf*/

#include <stdio.h>
#include <string.h>
#include <stdarg.h>

void vargPrint(const char* txt, ...)
{
	int i_copy = 0, i_txt_out = 0;
	char txt_out[1024] = {0}, *token, copy[1024], *ptr;
	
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
			token = strtok(copy + i_copy, "%");
			i_copy += sprintf(txt_out + i_txt_out, "%s", token);
			i_txt_out += i_copy;
			i_copy += 2;
			nextParmInt = va_arg(args, int);
			i_txt_out += sprintf(txt_out + i_txt_out, "%d", nextParmInt);
		}
		else if (*ptr == 's')
		{
			token = strtok(copy + i_copy, "%");
			i_copy += sprintf(txt_out + i_txt_out, "%s", token);
			i_txt_out += i_copy;
			i_copy += 2;
			nextParmString = va_arg(args, char*);
			i_txt_out += sprintf(txt_out + i_txt_out, "%s", nextParmString);
		}
		else if (*ptr == 'f')
		{
		
			token = strtok(copy + i_copy, "%");
			i_copy += sprintf(txt_out + i_txt_out, "%s", token);
			i_txt_out += i_copy;
			i_copy += 2;
			nextParmDbl = va_arg(args, double);
			i_txt_out += sprintf(txt_out + i_txt_out, "%f", nextParmDbl);
		}
		else if (*ptr == '%')
		{
			token = strtok(copy + i_copy, "%");
			i_copy += sprintf(txt_out + i_txt_out, "%s", token);
			i_txt_out += i_copy;
			i_copy += 2;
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
	char str[] = "name %s age %d hight %f ok.";
	vargPrint(str, "lior", 30, 1.82);
	return 0;	
}


