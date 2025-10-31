CC = gcc
CFLAGS = -g -Wall -Wextra -std=c99 -pedantic

TARGET = home_task_6

OBJS = main.o list.o getline.o

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all run check clean

run: all
	./$(TARGET)

check: all
	$(VALGRIND) ./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)