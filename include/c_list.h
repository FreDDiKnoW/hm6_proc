#ifndef C_LIST_H
#define C_LIST_H

#include <stddef.h>


typedef struct c_list c_list;

c_list* create_list(size_t initial_capacity);
void free_list(c_list* list);

int append_list(c_list* list, const char* fmt, ...);

void print_list(const c_list* list);
size_t get_list_size(const c_list* list);

void* get_element(const c_list* list, size_t index);

int get_element_type(const c_list* list, size_t index);

#endif