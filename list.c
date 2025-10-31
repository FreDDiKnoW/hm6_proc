#include "list.h"

#define DEFAULT_INITIAL_CAPACITY 10

List* create_list(size_t initial_capacity) {
    List* list = (List*)malloc(sizeof(List));
    if (list == NULL) {
        perror("Failed to allocate memory for list");
        return NULL;
    }

    list->size = 0;
    list->capacity = (initial_capacity > 0) ? initial_capacity : DEFAULT_INITIAL_CAPACITY;

    list->items = (ListItem*)malloc(list->capacity * sizeof(ListItem));
    if (list->items == NULL) {
        perror("Failed to allocate memory for list items");
        free(list); 
        return NULL;
    }

    return list;
}

void free_list(List* list) {
    if (list == NULL) {
        return;
    }
    
    free(list->items);
    free(list);
}

static int resize_list(List* list, size_t new_capacity) {
    ListItem* new_items = (ListItem*)realloc(list->items, new_capacity * sizeof(ListItem));
    
    if (new_items == NULL) {
        perror("Failed to reallocate list");
        return -1; 
    }
    
    list->items = new_items;
    list->capacity = new_capacity;
    return 0;
}

int append_list(List* list, void* item, list_data_type type) {
    if (list == NULL || item == NULL) {
        return -1;
    }

    if (list->size == list->capacity) {
        size_t new_capacity = list->capacity * 2;
        if (resize_list(list, new_capacity) != 0) {
            return -1; 
        }
    }

    list->items[list->size].item = item;
    list->items[list->size].type = type;
    list->size++;

    return 0;
}

int pop_list(List* list) { 
    if (list == NULL || list->size == 0) {
        return -1; 
    }

    list->size--;

    if (list->size > 0 && list->size <= list->capacity / 4) {
        size_t new_capacity = list->capacity / 2;
        if (new_capacity < DEFAULT_INITIAL_CAPACITY) {
            new_capacity = DEFAULT_INITIAL_CAPACITY;
        }
        resize_list(list, new_capacity); 
    }

    return 0;
}

void print_list(List* list) {
    if (list == NULL) return;

    printf("List size = %zu\n", list->size);
    for (size_t i = 0; i < list->size; i++) {
        ListItem* current = &list->items[i];
        
        switch (current->type) {
            case int_type:
                printf("%d ", *(int*)current->item);
                break;
            case float_type:
                printf("%f ", *(float*)current->item);
                break;
            case string_type:
                printf("%s ", (char*)current->item);
                break;
        }
    }
    printf("\n");
}

size_t get_list_size(List* list) {
    if (list == NULL) return 0;
    return list->size;
}

size_t get_list_capacity(List* list) {
    if (list == NULL) return 0;
    return list->capacity;
}