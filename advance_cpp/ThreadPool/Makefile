TARGET= Test

CC= g++

CFLAGS = -ansi -pedantic -Werror -Wall -Wconversion -g 
CFLAGS += -pthread 
CXXFLAGS = $(CFLAGS) -std=c++03
CPPFLAGS = -I../include
LDFLAGS= -g -pthread 

SOURCE= $(wildcard *.cpp)
OBJECT= $(SOURCE:.cpp=.o)

$(TARGET): $(OBJECT)

include depends

depends:
	$(CC) -MM $(CPPFLAGS) $(CXXFLAGS) $(SOURCE) > depends


run:$(TARGET)
	./$(TARGET)

clean:
	rm $(TARGET) *.o depends
