#include <stdio.h>
#include <string.h>
void insertPeople(char* _file)
{
	FILE* fp;
	int age_high_nameLen[3]; 
	char name[68];
	fp = fopen(_file, "a");
	if(fp == NULL)
	{
		return;
	}
	scanf("%d%d%s", &age_high_nameLen[0], &age_high_nameLen[1], name);
	age_high_nameLen[2] = strlen(name) + 1;
	fwrite(age_high_nameLen, sizeof(int), 3, fp);
	fwrite(name, 1, age_high_nameLen[2], fp);
	fclose(fp);
}

main()
{
	insertPeople("bin");
	return 0;
}
