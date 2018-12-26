# this is my target
TARGET = WordTable.out
.PHONY: run clean gdb

# General compilation flags

# The compiler will be gcc("CC" is MAKE variable)
CC = g++
# The compiler flags will be... ("CFLAGS" is MAKE variable)
CPPFLAGS = -ansi -pedantic -Wall -Werror -Wconversion -g -std=c++03
# The debugger flags will be... ("LDFLAGS" is MAKE variable)
LDFLAGS = -g

# Include directory

# All .c files in this directory are my sources
SOURCES=$(wildcard *.cpp)

# All .o files in this directory are my objects
OBJECTS=$(SOURCES:.cpp=.o)

# The default command, compile all the sources
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)   

#let's link library files into a static library

# Built-in recipe for link("include" is MAKE command), include call "depends"

include depends

# Compile the sources, going over the c.files and create new file with list of the h.files that need to be included to each c.file.
# In the next time, if there where no changes in the h.files thet are needed, the depends file will be exist so the include will go to the file instead of build new one. 
depends:
	$(CC) -MM $(SOURCES) > depends

clean:
	-rm $(TARGET) *.o depends

run:  $(TARGET)
	 ./$(TARGET)

gdb:  $(TARGET)
	 gdb -q ./$(TARGET)
	
