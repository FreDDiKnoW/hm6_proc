CC = gcc
CFLAGS = -g -Wall -Wextra -std=gnu99 -pedantic -rdynamic -no-pie -Iinclude

TARGET = home_task_7

OBJS = main.o src/list.o src/getline.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all run check clean crash

run: all
	./$(TARGET)

check: all
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

crash: all
	./$(TARGET) --crash

clean:
	rm -f $(TARGET) *.o src/*.o *.txt *.log