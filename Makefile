CC = gcc
CFLAGS = -I./include -Wall -Wextra

LIST_APP = test_list_app
GETLINE_APP = test_getline_app

all: test_list test_getline

test_list:
	$(CC) $(CFLAGS) src/list.c tests/test_list.c -o $(LIST_APP)
	@echo "-----------------------------"
	@echo "Running List Tests..."
	@./$(LIST_APP)
	@echo "-----------------------------"

test_getline:
	$(CC) $(CFLAGS) src/getline.c tests/test_getline.c -o $(GETLINE_APP)
	@echo "-----------------------------"
	@echo "Running Getline Tests..."
	@./$(GETLINE_APP)
	@echo "-----------------------------"

clean:
	rm -f $(LIST_APP) $(GETLINE_APP)

.PHONY: all test_list test_getline clean