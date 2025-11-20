#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>
#include <signal.h>    
#include <execinfo.h>  
#include "list.h"

void print_backtrace(void) {
    void *buffer[10];
    int size = backtrace(buffer, 10);
    char **symbols = backtrace_symbols(buffer, size);
    
    FILE* log_file = fopen("backtrace.log", "w");
    if (log_file) {
        fprintf(log_file, "Caught signal! Backtrace:\n");
        for (int i = 0; i < size; i++) {
            fprintf(log_file, "%s\n", symbols[i]);
            printf("%s\n", symbols[i]);
        }
        fclose(log_file);
        printf("Backtrace dumped to backtrace.log\n");
    }
    free(symbols);
}

void handle_sigsegv(int sig) {
    printf("\nCaught signal %d (Segmentation Fault)\n", sig);
    print_backtrace();
    _exit(EXIT_FAILURE);
}

void trigger_crash() {
    printf("Triggering a crash for demonstration...\n");
    int *ptr = NULL;
    *ptr = 42;
}


//Tests

void test_task1_variant2(){
    printf("\nTask 1:Test, Edge Cases\n");

    c_list* list = create_list(2); //resize
    assert(list != NULL);

    // 1. Test Empty List Operations
    printf("[1.1] Testing empty list operations...\n");
    assert(list->get_size(list) == 0);
    assert(list->pop(list) == -1); 
    int dummy = 999;
    assert(list->find_index(list, &dummy, int_type) == -1);

    // 2. Test Insert & Resize (Stress Test)
    printf("[1.2] Testing resizing (adding 20 items to capacity 2)...\n");
    for (int i = 0; i < 20; i++) {
        list->append(list, &i, int_type);
    }
    assert(list->get_size(list) == 20);
    assert(list->get_capacity(list) >= 20); 
    int idx_check = 15;
    int found_idx = list->find_index(list, &idx_check, int_type);
    assert(found_idx == 15); 

    // 3. Test Find Non-Existent
    printf("[1.3] Testing finding missing element...\n");
    int missing = -500;
    assert(list->find_index(list, &missing, int_type) == -1);

    // 4. Test Insert Out of Bounds
    printf("[1.4] Testing insert at huge index (should append)...\n");
    int val_insert = 777;
    list->insert(list, 1000, &val_insert, int_type); 
    
    assert(list->get_size(list) == 21);
    
    printf("List operations check passed!\n");
    list->free(list);
}

void test_task2_io(){
    printf("\nTask 2: File I/O Edge Cases\n");

    // 1. Empty List IO
    printf("[2.1] Saving and loading empty list...\n");
    c_list* empty_list = create_list(5);
    const char* empty_file = "test_empty.txt";
    
    assert(empty_list->dump_to_file(empty_list, empty_file) == 0);
    
    c_list* loaded_empty = create_list_from_file(empty_file);
    assert(loaded_empty != NULL);
    assert(loaded_empty->get_size(loaded_empty) == 0);
    
    empty_list->free(empty_list);
    loaded_empty->free(loaded_empty);

    // 2. Non-existent file
    printf("[2.2] Loading non-existent file...\n");
    c_list* ghost = create_list_from_file("ghost_file_xyz.txt");
    assert(ghost == NULL); //NULL

    // 3. Mixed Types IO
    printf("[2.3] Saving mixed types...\n");
    c_list* mixed = create_list(5);
    int i_val = 42;
    float f_val = 3.14f;
    char* s_val = "HelloCode";

    mixed->append(mixed, &i_val, int_type);
    mixed->append(mixed, &f_val, float_type);
    mixed->append(mixed, s_val, string_type);

    assert(mixed->dump_to_file(mixed, "test_mixed.txt") == 0);
    
    c_list* loaded_mixed = create_list_from_file("test_mixed.txt");
    assert(loaded_mixed != NULL);
    assert(loaded_mixed->get_size(loaded_mixed) == 3);
    printf("Loaded mixed list: ");
    loaded_mixed->print(loaded_mixed);

    mixed->free(mixed);
    loaded_mixed->free(loaded_mixed);
    
    printf("File I/O checks passed!\n");
}

int main(int argc, char *argv[]) {
    struct sigaction sa;
    sa.sa_handler = handle_sigsegv;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGSEGV, &sa, NULL);

    if (argc > 1 && strcmp(argv[1], "--crash") == 0) {
        trigger_crash();
    }

    test_task1_variant2();
    test_task2_io();

    return 0;
}