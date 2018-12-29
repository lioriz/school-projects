TARGET = main.out

CC = g++
CPPFLAGS = -ansi -pedantic -Wall -Werror -Wconversion -g -std=c++03
LDFLAGS = -g

INC_DIR = ../include
LIB_PATH = ../LIB

CPPFLAGS += -I$(INC_DIR)

SOURCES=$(wildcard *.cpp)

OBJECTS=$(SOURCES:.cpp=.o)

$(TARGET): $(OBJECTS) libs
	$(CC) $(OBJECTS) -o $(TARGET) -Wl,-rpath=$(LIB_PATH) -L$(LIB_PATH) -l SOUR -l DEST -l CONVER

libs:
	make -C conversion $@
	make -C dest $@
	make -C Source $@

clean:
	make -C conversion $@
	make -C dest $@
	make -C Source $@
	-rm $(TARGET) *.o depends


include depends	

depends:
	$(CC) -MM -I$(INC_DIR) $(SOURCES) > depends
