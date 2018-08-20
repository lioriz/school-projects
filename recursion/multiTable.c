#include <stdio.h>

void rowSet(int _row, int _col)
{
	if(_col== 0)
	{
		return;
	}
	rowSet(_row, _col-1);
	printf("%2d ",_row * _col );
	return;
}

void multiTable(int _row, int _col)
{
	if(_row == 0)
	{
		return;
	}
	multiTable(_row-1, _col);
	rowSet(_row, _col);
	printf("\n");
	return;
}

int main()
{
	multiTable(7, 7);
	return 0;
}
