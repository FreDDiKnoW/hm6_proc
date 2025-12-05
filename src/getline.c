#include "getline.h"
#include <string.h> 
#include <stdio.h>  

ssize_t custom_getline(char **lineptr, size_t *n, const char *source) {
    if (lineptr == NULL || n == NULL || source == NULL) {
        return -1; 
    }

    size_t len = strlen(source);
    size_t required_size = len + 1; 
    char* new_ptr = NULL;

    if (*lineptr == NULL || *n == 0) {
        new_ptr = (char*)malloc(required_size);
        if (new_ptr == NULL) {
            perror("getline malloc failed");
            return -1;
        }
        *n = required_size;
    
    } else if (*n < required_size) {
        new_ptr = (char*)realloc(*lineptr, required_size);
        if (new_ptr == NULL) {
            perror("getline realloc failed");
            return -1;
        }
        *n = required_size;
    
    } else {
        new_ptr = *lineptr; 
    }

    *lineptr = new_ptr;      
    strcpy(*lineptr, source); 

    return len; 
}