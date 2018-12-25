# this is my target
TARGET = SockRow.out
.PHONY: run clean gdb

# General compilation flags

# The compiler will be gcc("CC" is MAKE variable)
CC = gcc
# The compiler flags will be... ("CFLAGS" is MAKE variable)
CFLAGS = -ansi -pedantic -Wall -Werror -g
# The debugger flags will be... ("LDFLAGS" is MAKE variable)
LDFLAGS = -g

INC_DIR = ../../include

LIB_PATH = ../../LIB

CFLAGS += -I$(INC_DIR)

# Include directory

# All .c files in this directory are my sources
SOURCE = SockRow.c
 

# All .o files in this directory are my objects
OBJECT = SockRow.o

# The default command, compile all the sources



SockRow: $(OBJECT)
	$(CC) $(OBJECT) -o $(TARGET)   

# Built-in recipe for link("include" is MAKE command), include call "depends"

include depends

# Compile the sources, going over the c.files and create new file with list of the h.files that need to be included to each c.file.
# In the next time, if there where no changes in the h.files thet are needed, the depends file will be exist so the include will go to the file instead of build new one. 
depends:
	$(CC) -MM -I$(INC_DIR) $(SOURCE) > depends

clean:
	-rm $(TARGET) *.o depends

gdb:  $(TARGET)
	 gdb -q ./$(TARGET)
	
