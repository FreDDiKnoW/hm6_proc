#include "list.h"

#define DEFAULT_INITIAL_CAPACITY 10

static int resize_list(c_list* list, size_t new_capacity) {
    ListItem* new_items = (ListItem*)realloc(list->items, new_capacity * sizeof(ListItem));
    if (new_items == NULL) {
        perror("Failed to reallocate list");
        return -1;
    }
    list->items = new_items;
    list->capacity = new_capacity;
    return 0;
}

static int list_append(c_list* self, void* item, list_data_type type) {
    if (self == NULL || item == NULL) return -1;

    if (self->size == self->capacity) {
        if (resize_list(self, self->capacity * 2) != 0) return -1;
    }
    void* stored_item = NULL;
    if (type == int_type) {
        stored_item = malloc(sizeof(int));
        *(int*)stored_item = *(int*)item;
    } else if (type == float_type) {
        stored_item = malloc(sizeof(float));
        *(float*)stored_item = *(float*)item;
    } else if (type == string_type) {
        stored_item = strdup((char*)item);
    }

    if (stored_item == NULL) return -1;

    self->items[self->size].item = stored_item;
    self->items[self->size].type = type;
    self->size++;
    return 0;
}

static int list_pop(c_list* self) {
    if (self == NULL || self->size == 0) return -1;
    free(self->items[self->size - 1].item);
    self->size--;

    if (self->size > 0 && self->size <= self->capacity / 4) {
        size_t new_capacity = self->capacity / 2;
        if (new_capacity < DEFAULT_INITIAL_CAPACITY) new_capacity = DEFAULT_INITIAL_CAPACITY;
        resize_list(self, new_capacity);
    }
    return 0;
}

static void list_print(const c_list* self) {
    if (self == NULL) return;
    printf("List (size=%zu): [ ", self->size);
    for (size_t i = 0; i < self->size; i++) {
        ListItem* current = &self->items[i];
        switch (current->type) {
            case int_type: printf("%d ", *(int*)current->item); break;
            case float_type: printf("%.2f ", *(float*)current->item); break;
            case string_type: printf("'%s' ", (char*)current->item); break;
        }
    }
    printf("]\n");
}

static size_t list_get_size(const c_list* self) { return self ? self->size : 0; }
static size_t list_get_capacity(const c_list* self) { return self ? self->capacity : 0; }

static void list_free(c_list* self) {
    if (self == NULL) return;
    for (size_t i = 0; i < self->size; i++) {
        free(self->items[i].item); 
    }
    free(self->items);
    free(self);
}

static int list_find_index(const c_list* self, void* item, list_data_type type) {
    for (size_t i = 0; i < self->size; i++) {
        if (self->items[i].type == type) {
            bool match = false;
            if (type == int_type) match = (*(int*)self->items[i].item == *(int*)item);
            else if (type == float_type) match = (*(float*)self->items[i].item == *(float*)item);
            else if (type == string_type) match = (strcmp((char*)self->items[i].item, (char*)item) == 0);
            
            if (match) return (int)i;
        }
    }
    return -1;
}

static void list_insert(c_list* self, size_t pos, void* item, list_data_type type) {
    if (pos > self->size) pos = self->size; 
    int dummy = 0;
    list_append(self, &dummy, int_type); 
    
    for (size_t i = self->size - 1; i > pos; i--) {
        free(self->items[i].item);
        self->items[i] = self->items[i-1];
    }

    if (pos == self->size -1) {
        free(self->items[pos].item);
    }

    void* stored_item = NULL;
    if (type == int_type) { stored_item = malloc(sizeof(int)); *(int*)stored_item = *(int*)item; }
    else if (type == float_type) { stored_item = malloc(sizeof(float)); *(float*)stored_item = *(float*)item; }
    else if (type == string_type) { stored_item = strdup((char*)item); }

    self->items[pos].item = stored_item;
    self->items[pos].type = type;
}

//Task 2:

static int list_dump_to_file(const c_list* self, const char* filename) {
    FILE* f = fopen(filename, "w"); 
    if (!f) {
        perror("Error opening file for writing");
        return -1;
    }

    for (size_t i = 0; i < self->size; i++) {
        ListItem* cur = &self->items[i];
        if (cur->type == int_type) fprintf(f, "INT %d\n", *(int*)cur->item);
        else if (cur->type == float_type) fprintf(f, "FLOAT %f\n", *(float*)cur->item);
        else if (cur->type == string_type) fprintf(f, "STR %s\n", (char*)cur->item);
    }

    if (fclose(f) != 0) { 
        perror("Error closing file");
        return -1;
    }
    return 0;
}

c_list* create_list_from_file(const char* filename) {
    FILE* f = fopen(filename, "r"); 
    if (!f) return NULL;

    c_list* list = create_list(10);
    char type_buf[10];
    char val_buf[256];

    while (fscanf(f, "%9s", type_buf) == 1) { // Simple parsing
        if (strcmp(type_buf, "INT") == 0) {
            int val;
            fscanf(f, "%d", &val);
            list->append(list, &val, int_type);
        } else if (strcmp(type_buf, "FLOAT") == 0) {
            float val;
            fscanf(f, "%f", &val);
            list->append(list, &val, float_type);
        } else if (strcmp(type_buf, "STR") == 0) {
            fscanf(f, "%255s", val_buf);
            list->append(list, val_buf, string_type);
        }
    }
    fclose(f);
    return list;
}

//Initialization

c_list* create_list(size_t initial_capacity) {
    c_list* list = (c_list*)malloc(sizeof(c_list));
    if (!list) { perror("Malloc list failed"); return NULL; }

    list->capacity = (initial_capacity > 0) ? initial_capacity : DEFAULT_INITIAL_CAPACITY;
    list->size = 0;
    list->items = (ListItem*)malloc(list->capacity * sizeof(ListItem));
    
    if (!list->items) {
        perror("Malloc items failed");
        free(list);
        return NULL;
    }

    list->append = list_append;
    list->pop = list_pop;
    list->print = list_print;
    list->free = list_free;
    list->get_size = list_get_size;
    list->get_capacity = list_get_capacity;
    list->dump_to_file = list_dump_to_file;
    list->find_index = list_find_index;
    list->insert = list_insert;

    return list;
}