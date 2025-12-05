CC = gcc
CFLAGS = -g -Wall -Wextra -std=gnu99 -pedantic -fPIC -Iinclude
LDFLAGS = -L. -lc_list -Wl,-rpath=.

TARGET = main
LIB_NAME = libc_list.so

all: $(TARGET)

$(LIB_NAME): src/c_list.c
    $(CC) $(CFLAGS) -shared -o $@ $^

$(TARGET): main.o $(LIB_NAME)
    $(CC) -o $@ main.o $(LDFLAGS)

main.o: main.c
    $(CC) $(CFLAGS) -c main.c -o main.o

clean:
    rm -f $(TARGET) *.o *.so