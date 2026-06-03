CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = annuaire
SRC     = main.c student.c sort.c io.c
OBJ     = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
