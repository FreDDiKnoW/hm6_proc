#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

typedef enum {
    int_type,
    float_type,
    string_type
} list_data_type;

typedef struct {
    void* item;
    list_data_type type;
} ListItem;

typedef struct {
    ListItem* items; 
    size_t size;     
    size_t capacity; 
} List;

List* create_list(size_t initial_capacity);

int append_list(List* list, void* item, list_data_type type);

int pop_list(List* list); 

void free_list(List* list); 

void print_list(List* list);

size_t get_list_size(List* list);

size_t get_list_capacity(List* list);

#endif 