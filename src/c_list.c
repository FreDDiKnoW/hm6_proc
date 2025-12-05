#define _GNU_SOURCE
#include "c_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h> 

#define DEFAULT_CAPACITY 10

typedef enum {
    INT_TYPE,
    FLOAT_TYPE,
    STRING_TYPE
} list_type;

typedef struct {
    void* item;
    list_type type;
} ListItem;

struct c_list {
    ListItem* items;
    size_t size;
    size_t capacity;
};


static int resize_list(c_list* list) {
    size_t new_cap = list->capacity * 2;
    ListItem* new_items = realloc(list->items, new_cap * sizeof(ListItem));
    if (!new_items) return -1;
    list->items = new_items;
    list->capacity = new_cap;
    return 0;
}

c_list* create_list(size_t initial_capacity) {
    c_list* list = malloc(sizeof(c_list));
    if (!list) return NULL;
    
    list->capacity = (initial_capacity > 0) ? initial_capacity : DEFAULT_CAPACITY;
    list->size = 0;
    list->items = malloc(list->capacity * sizeof(ListItem));
    
    if (!list->items) {
        free(list);
        return NULL;
    }
    return list;
}
// append_list(lst, 'd' 23


int append_list(c_list* list, const char* fmt, ...) {
    if (!list || !fmt) return -1;

    if (list->size == list->capacity) {
        if (resize_list(list) != 0) return -1;
    }

    va_list args;
    va_start(args, fmt); 

    void* stored_item = NULL;
    list_type type;

    if (strcmp(fmt, "d") == 0) {
        int val = va_arg(args, int); 
        stored_item = malloc(sizeof(int));
        *(int*)stored_item = val;
        type = INT_TYPE;
    } 
    else if (strcmp(fmt, "f") == 0) {
        float val = (float)va_arg(args, double); 
        stored_item = malloc(sizeof(float));
        *(float*)stored_item = val;
        type = FLOAT_TYPE;
    } 
    else if (strcmp(fmt, "s") == 0) {
        char* val = va_arg(args, char*); 
        stored_item = strdup(val);
        type = STRING_TYPE;
    }
    else {
        va_end(args);
        return -1; 
    }

    va_end(args); 

    if (!stored_item) return -1;

    list->items[list->size].item = stored_item;
    list->items[list->size].type = type;
    list->size++;

    return 0;
}


void* get_element(const c_list* list, size_t index) {
    if (!list || index >= list->size) return NULL;
    return list->items[index].item;
}

int get_element_type(const c_list* list, size_t index) {
    if (!list || index >= list->size) return -1;
    return (int)list->items[index].type;
}

void print_list(const c_list* list) {
    if (!list) return;
    for (size_t i = 0; i < list->size; i++) {
        switch (list->items[i].type) {
            case INT_TYPE: printf("%d ", *(int*)list->items[i].item); break;
            case FLOAT_TYPE: printf("%.2f ", *(float*)list->items[i].item); break;
            case STRING_TYPE: printf("%s ", (char*)list->items[i].item); break;
        }
    }
    printf("\n");
}

size_t get_list_size(const c_list* list) {
    return list ? list->size : 0;
}

void free_list(c_list* list) {
    if (!list) return;
    for (size_t i = 0; i < list->size; i++) {
        free(list->items[i].item);
    }
    free(list->items);
    free(list);
}