#include <stdio.h>
#include <assert.h>
#include "../include/list.h"

int main(void) {
    printf("--- Running Task 1 Tests (List) ---\n");

    int a_int = 5;
    float a_float = 3.14f;
    char* a_str = "hello";
    
    int b_int = 10;
    char* b_str = "world";

    c_list* listA = create_list(100); 
    c_list* listB = create_list(100); 

    assert(listA != NULL && listB != NULL);
    assert(listA->get_size(listA) == 0);
    assert(listA->get_capacity(listA) == 100);
    
    listA->append(listA, &a_int, int_type);
    listA->append(listA, &a_float, float_type);
    listA->append(listA, a_str, string_type);
    
    printf("List A:\n");
    listA->print(listA); 
    printf("A size: %zu, capacity: %zu\n", listA->get_size(listA), listA->get_capacity(listA)); 
    assert(listA->get_size(listA) == 3);
    
    listB->append(listB, &b_int, int_type);
    listB->append(listB, b_str, string_type);

    printf("List B:\n");
    listB->print(listB); 
    printf("B size: %zu, capacity: %zu\n", listB->get_size(listB), listB->get_capacity(listB)); 
    assert(listB->get_size(listB) == 2);
    
    printf("Popped last element from List A\n");
    listA->pop(listA);
    printf("List A after pop:\n");
    listA->print(listA); 
    printf("A size: %zu\n", listA->get_size(listA)); 
    assert(listA->get_size(listA) == 2);

    listA->free(listA);
    listB->free(listB);
    
    printf("Task 1 Tests Passed!\n");
    return 0;
}