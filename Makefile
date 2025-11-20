CC = gcc
CFLAGS = -g -Wall -Wextra -std=gnu99 -pedantic -rdynamic -no-pie

TARGET = home_task_7
OBJS = main.o list.o getline.o

VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all run check clean crash

run: all
	./$(TARGET)

check: all
	$(VALGRIND) ./$(TARGET)

crash: all
	./$(TARGET) --crash

clean:
	rm -f $(TARGET) $(OBJS) *.txt *.log