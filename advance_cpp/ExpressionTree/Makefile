TARGET=Test

CC=g++

CXXFLAGS=-ansi -pedantic -Wall -Wconversion -Werror -g -std=c++03
LDFLAGS=-g

SOURCES=$(wildcard *.cpp)
OBJECT=$(SOURCES:.cpp=.o)

$(TARGET): $(OBJECT)

include depends

depends:
	$(CC) -MM $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) > depends
	
clean:
	rm $(TARGET) *.o depends

run:$(TARGET)
	./$(TARGET)
