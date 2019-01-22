#this is my target
TARGET = CTranslation

CC = gcc

CFLAGS = -ansi -pedantic -Wall -Werror -Wconversion -g

LDFLAGS = -g

SOURCE= $(wiledcard *.c)
OBJECT= $(SOURCE:.c=.o)

$(TARGET): $(OBJECT)

run:$(TARGET)
	./$(TARGET)

clean:
	rm $(TARGET) *.o
