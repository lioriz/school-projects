# this is my target
TARGET = test.out
.PHONY: run clean gdb

# General compilation flags

# The compiler will be gcc("CC" is MAKE variable)
CC = g++
# The compiler flags will be... ("CFLAGS" is MAKE variable)
CPPFLAGS = -ansi -pedantic -Wall -Werror -g
# The debugger flags will be... ("LDFLAGS" is MAKE variable)
LDFLAGS = -g

# Include directory

INC_DIR=../include
LIB_PATH=../LIB

CPPFLAGS+=-I$(INC_DIR) 

# All .c files in this directory are my sources
SOURCES= Test.cpp AgentFactory.cpp ../Server/Server.cpp AgentConfig.cpp

# All .o files in this directory are my objects
OBJECTS=$(SOURCES:.cpp=.o)

# The default command, compile all the sources
$(TARGET): $(OBJECTS) lib
	$(CC) $(OBJECTS) -o $(TARGET)  -ldl   



# Built-in recipe for link("include" is MAKE command), include call "depends"

include depends

# Compile the sources, going over the c.files and create new file with list of the h.files that need to be included to each c.file.
# In the next time, if there where no changes in the h.files thet are needed, the depends file will be exist so the include will go to the file instead of build new one. 
depends:
	$(CC) -MM $(SOURCES) -I$(INC_DIR) $(LIB_SRC) > depends

lib:
	g++ -shared Sprinkler.cpp -I$(INC_DIR) -g -fPIC -o $(LIB_PATH)/libSprinkler.so
	g++ -shared FireDetector.cpp -I$(INC_DIR) -g -fPIC -o $(LIB_PATH)/libFireDetector.so

clean:
	-rm $(TARGET) *.o depends

run:  $(TARGET)
	 ./$(TARGET)

gdb:  $(TARGET)
	 gdb -q ./$(TARGET)
	
