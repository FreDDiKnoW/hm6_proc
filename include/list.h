#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef enum {
    int_type,
    float_type,
    string_type
} list_data_type;

typedef struct c_list c_list; 

typedef struct {
    void* item;
    list_data_type type;
} ListItem;

struct c_list {
    ListItem* items;
    size_t size;
    size_t capacity;
    int (*append)(struct c_list* self, void* item, list_data_type type);
    int (*pop)(struct c_list* self);
    void (*print)(const struct c_list* self);
    void (*free)(struct c_list* self);
    size_t (*get_size)(const struct c_list* self);
    size_t (*get_capacity)(const struct c_list* self);
    int (*dump_to_file)(const struct c_list* self, const char* filename);
    int (*find_index)(const struct c_list* self, void* item, list_data_type type);
    void (*insert)(struct c_list* self, size_t pos, void* item, list_data_type type);
};

c_list* create_list(size_t initial_capacity);
c_list* create_list_from_file(const char* filename);

#endif