# this is my target
TARGET=calculate

.PHONY: run clean gdb mklibs

# General compilation flags

# The compiler will be gcc("CC" is MAKE variable)
CC=gcc
# The compiler flags will be... ("CFLAGS" is MAKE variable)
CFLAGS=-ansi -pedantic -Wall -Werror -g 
# The debugger flags will be... ("LDFLAGS" is MAKE variable)
LDFLAGS=-g

# Include directory
INC_DIR=./include
LIB_PATH=../../LIB
CFLAGS+=-I$(INC_DIR) 


# The tests .c files in this directory are my sources and the functions are going to library
SOURCES=calculate.c

# All .o files in this directory are my objects
OBJECTS=$(SOURCES:.c=.o)
LIB_OBJ=$(LIB_SRC:.c=.o)

# The default command, compile all the sources
$(TARGET): $(OBJECTS) libs
	$(CC) $(OBJECTS) -o $(TARGET) -ldl

#let's link library files into a static library

libs: mklibs libcal.a 

mklibs:
	mkdir -p $(LIB_PATH)

libcal.a: $(LIB_OBJ) 
	$(CC) -shared -I$(INC_DIR) sub.c -fPIC -o $(LIB_PATH)/libsub.so
	$(CC) -shared -I$(INC_DIR) add.c -fPIC -o $(LIB_PATH)/libadd.so
	$(CC) -shared -I$(INC_DIR) multy.c -fPIC -o $(LIB_PATH)/libmulty.so
	$(CC) -shared -I$(INC_DIR) div.c -fPIC -o $(LIB_PATH)/libdiv.so
	
# Built-in recipe for link("include" is MAKE command), include call "depends"

include depends

# Compile the sources, going over the c.files and create new file with list of the h.files that need to be included to each c.file.
# In the next time, if there where no changes in the h.files thet are needed, the depends file will be exist so the include will go to the file instead of build new one. 

depends:
	$(CC) -MM -I$(INC_DIR) $(SOURCES) $(LIB_SRC) > depends

clean:
	-rm $(TARGET) *.o depends

run:  $(TARGET)
	./$(TARGET)

gdb:  $(TARGET)
	gdb -q ./$(TARGET)

	
	 
	
