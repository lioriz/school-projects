TARGET= Test

CC= g++

CPPFLAGS= -ansi -pedantic -Werror -Wall -Wconversion -pthread -g 

LDFLAGS= -g -pthread 

SOURCE= $(wildcard *.cpp)
OBJECT= $(SOURCE:.cpp=.o)

$(TARGET): $(OBJECT)

include depends

depends:
	$(CC) -MM $(SOURCES) > depends


run:$(TARGET)
	./$(TARGET)

clean:
	rm $(TARGET) *.o depends
