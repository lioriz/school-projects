// you can write to stdout for debugging purposes, e.g.
// printf("this is a debug message\n");

int Max(int a, int b)
{
    return (a > b) ? a : b;
}

int abs(int num)
{
    return (num < 0) ? num * -1 : num;
}

int solution(int X[], int Y[], int N) {
    // write your code in C99 (gcc 6.2.0)
    int i, j, min = 0, dist = 0;
    
    min = Max(abs(X[0] - X[1]), abs(Y[0] - Y[1]));
    
    for(i = 0 ; i < N ; ++i)
    {
        for(j = i + 1 ; j < N ; ++j)    
        {
            dist = Max(abs(X[i] - X[j]), abs(Y[i] - Y[j]));
            
            min = (dist < min) ? dist : min;
        }
    }
    
    return min / 2;
}
