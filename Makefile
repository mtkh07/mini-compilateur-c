CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

# Link: .o files -> final program
compilo: src/main.o src/lecture.o
	$(CC) src/main.o src/lecture.o -o compilo

# Compile: main.c -> main.o
src/main.o: src/main.c include/lecture.h
	$(CC) $(CFLAGS) -c src/main.c -o src/main.o

# Compile: lecture.c -> lecture.o
src/lecture.o: src/lecture.c include/lecture.h
	$(CC) $(CFLAGS) -c src/lecture.c -o src/lecture.o

# Delete generated files
clean:
	-del /Q /F src\*.o compilo.exe

.PHONY: clean