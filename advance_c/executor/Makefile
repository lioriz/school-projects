# this is my target
TARGET=executorMU.out
LIBS=ADS

.PHONY: run clean gdb mklibs

# General compilation flags

# The compiler will be gcc("CC" is MAKE variable)
CC=gcc
# The compiler flags will be... ("CFLAGS" is MAKE variable)
CFLAGS=-ansi -pedantic -Wall -Werror -g 
# The debugger flags will be... ("LDFLAGS" is MAKE variable)
LDFLAGS=-g

# Include directory
INC_DIR=../../include
LIB_PATH=../../LIB
CFLAGS+=-I$(INC_DIR) 


# The tests .c files in this directory are my sources and the functions are going to library
SOURCES=executorMU.c
LIB_SRC=executor.c executeTime.c task.c priorityQueue.c

# All .o files in this directory are my objects
OBJECTS=$(SOURCES:.c=.o)
LIB_OBJ=$(LIB_SRC:.c=.o)

# The default command, compile all the sources
$(TARGET): $(OBJECTS) libs libsd
	$(CC) $(OBJECTS) -o $(TARGET) -Wl,-rpath=$(LIB_PATH) -L$(LIB_PATH) -l ADS   

#let's link library files into a static library

libs: mklibs libADS.a 

libsd: mklibs libADS.so

mklibs:
	mkdir -p $(LIB_PATH)

libADS.a: $(LIB_OBJ) 
	ar rcs $(LIB_PATH)/libADS.a $(LIB_OBJ)
	
libADS.so:
	gcc -shared $(LIB_SRC) -I$(INC_DIR) -fPIC -o $(LIB_PATH)/libADS_EXECUTOR.so
    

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

	
	 
	
