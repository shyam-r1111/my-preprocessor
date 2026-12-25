CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic
TARGET = mypreprocessor
OBJS = main.o preprocessor.o comment_removal.o file_inclusion.o macro_handler.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c preprocessor.h
	$(CC) $(CFLAGS) -c main.c

preprocessor.o: preprocessor.c preprocessor.h comment_removal.h file_inclusion.h macro_handler.h
	$(CC) $(CFLAGS) -c preprocessor.c

comment_removal.o: comment_removal.c comment_removal.h
	$(CC) $(CFLAGS) -c comment_removal.c

file_inclusion.o: file_inclusion.c file_inclusion.h
	$(CC) $(CFLAGS) -c file_inclusion.c

macro_handler.o: macro_handler.c macro_handler.h
	$(CC) $(CFLAGS) -c macro_handler.c

clean:
	rm -f $(OBJS) $(TARGET) *.i

.PHONY: clean
