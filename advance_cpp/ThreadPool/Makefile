TARGET= Test

CC= g++

CPPFLAGS= -ansi -pedantic -Werror -Wall -Wconversion -pthread -g 

LDFLAGS= -g

INC_DIR= ../ThreadPool

CPPFLAGS+= -I$(INC_DIR) 

SOURCE= $(wildcard *.cpp)
OBJECT= $(SOURCE:.cpp=.o)

$(TARGET): $(OBJECT)
	$(CC) $(OBJECT) -pthread 

include depends

depends:
	$(CC) -MM -I$(INC_DIR) $(SOURCES) > depends


run:$(TARGET)
	./$(TARGET)

clean:
	rm $(TARGET) *.o
