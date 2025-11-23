CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
SRC = src/main.c src/banco.c
OBJ = $(SRC:.c=.o)
EXEC = banco

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(EXEC)