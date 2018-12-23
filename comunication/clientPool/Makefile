# this is my target
TARGET1 = ClientPool.out
TARGET2 = client.out
TARGET3 = server.out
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
SOURCE1 = ClientPool.c
SOURCE2 = client.c
SOURCE3 = server.c
 

# All .o files in this directory are my objects
OBJECT1 = ClientPool.o
OBJECT2 = client.o
OBJECT3 = server.o

# The default command, compile all the sources

all: clientPool client server

clientPool: $(OBJECT1)
	$(CC) $(OBJECT1) -o $(TARGET1)   

client: $(OBJECT2)
	$(CC) $(OBJECT2) -o $(TARGET2)    

server: $(OBJECT3)
	$(CC) $(OBJECT3) -o $(TARGET3) -Wl,-rpath=$(LIB_PATH) -L$(LIB_PATH) -l ADS   

# Built-in recipe for link("include" is MAKE command), include call "depends"

include depends

# Compile the sources, going over the c.files and create new file with list of the h.files that need to be included to each c.file.
# In the next time, if there where no changes in the h.files thet are needed, the depends file will be exist so the include will go to the file instead of build new one. 
depends:
	$(CC) -MM -I$(INC_DIR) $(SOURCE1) $(SOURCE2) $(SOURCE3) > depends

clean:
	-rm $(TARGET1) $(TARGET2) $(TARGET3) *.o depends

gdb:  $(TARGET)
	 gdb -q ./$(TARGET)
	
