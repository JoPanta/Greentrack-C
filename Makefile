CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

SRC = src/main.c src/ficheiros.c src/plantas.c src/tarefas.c src/regas.c
OBJ = $(SRC:.c=.o)

TARGET = greentrack

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)