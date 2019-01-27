int* foo()
{
	int x = 9, *y;
	
	*y = 9;
	
	return &x;
}

int main()
{
	foo();
	
	
	return 17;
}
