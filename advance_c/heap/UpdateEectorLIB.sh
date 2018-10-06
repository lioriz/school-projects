cd ../vector/
make clean
gcc -g -ansi -pedantic -Wall -Werror -I../../include -c Vector.c
ar rcs libADS.a Vector.o
mkdir ../../LIB
mv libADS.a ../../LIB/
