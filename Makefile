CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

# Link: all .o files -> final program
compilo: $(OBJ)
	$(CC) $(OBJ) -o compilo

# Compile: any src/x.c -> src/x.o (also rebuilt if a header changes)
src/%.o: src/%.c $(wildcard include/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

# Delete generated files (Windows)
clean:
	-del /Q /F src\*.o compilo.exe

.PHONY: clean