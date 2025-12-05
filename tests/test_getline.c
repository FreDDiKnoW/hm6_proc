#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "getline.h"

int main(void) {
    printf("--- Running Task 2 Tests (getline) ---\n");
    
    char *line = NULL; 
    size_t len = 0;   
    ssize_t nread;

    const char *test_str1 = "Hello, world!";
    nread = custom_getline(&line, &len, test_str1);
    assert(nread != -1);
    assert((size_t)nread == strlen(test_str1)); 
    assert(strcmp(line, test_str1) == 0); 
    printf("Test 1 passed\n");

    const char *test_str2 = "";
    nread = custom_getline(&line, &len, test_str2);
    assert(nread != -1);
    assert(nread == 0); 
    assert(strcmp(line, test_str2) == 0); 
    printf("Test 2 passed\n");
    
    const char *test_str3 = "This is a much longer string that should trigger realloc";
    nread = custom_getline(&line, &len, test_str3);
    
    assert(nread != -1);
    assert((size_t)nread == strlen(test_str3));
    assert(strcmp(line, test_str3) == 0);
    printf("Test 3 passed\n");

    free(line); 

    printf("Task 2 Tests Passed!\n");
    return 0;
}