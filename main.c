#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "list.h"
#include "getline.h"

void test_task1() {
    printf("--- Running Task 1 Tests (List) ---\n");

    int a_int = 5;
    float a_float = 3.14f;
    char* a_str = "hello";
    
    int b_int = 10;
    char* b_str = "world";

    List* listA = create_list(100); 
    List* listB = create_list(100); 

    assert(listA != NULL && listB != NULL);
    assert(get_list_size(listA) == 0);
    assert(get_list_capacity(listA) == 100);
    
    append_list(listA, &a_int, int_type);
    append_list(listA, &a_float, float_type);
    append_list(listA, a_str, string_type);
    
    printf("List A:\n");
    print_list(listA); 
    printf("A size: %zu, capacity: %zu\n", get_list_size(listA), get_list_capacity(listA)); 
    assert(get_list_size(listA) == 3);
    
    append_list(listB, &b_int, int_type);
    append_list(listB, b_str, string_type);

    printf("List B:\n");
    print_list(listB); 
    printf("B size: %zu, capacity: %zu\n", get_list_size(listB), get_list_capacity(listB)); 
    assert(get_list_size(listB) == 2);
    
    printf("Popped last element from List A\n");
    pop_list(listA);
    printf("List A after pop:\n");
    print_list(listA); 
    printf("A size: %zu\n", get_list_size(listA)); 
    assert(get_list_size(listA) == 2);

    free_list(listA);
    free_list(listB);
    
    printf("Task 1 Tests Passed!\n");
}

void test_task2() {
    printf("\n--- Running Task 2 Tests (getline) ---\n");
    
    char *line = NULL; 
    size_t len = 0;   
    ssize_t nread;

    const char *test_str1 = "Hello, world!";
    nread = custom_getline(&line, &len, test_str1);
    assert(nread == (ssize_t)strlen(test_str1));
    assert(strcmp(line, test_str1) == 0); 
    printf("Test 1 passed\n");

    const char *test_str2 = "";
    nread = custom_getline(&line, &len, test_str2);
    assert(nread == 0); 
    assert(strcmp(line, test_str2) == 0); 
    printf("Test 2 passed\n");
    
    const char *test_str3 = "This is a much longer string that should trigger realloc";
    nread = custom_getline(&line, &len, test_str3);
    assert(nread == (ssize_t)strlen(test_str3));
    assert(strcmp(line, test_str3) == 0);
    printf("Test 3 passed\n");

    free(line); 

    printf("Task 2 Tests Passed!\n");
}

int main(void) {
    test_task1();
    test_task2();
    return 0;
}