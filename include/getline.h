#ifndef GETLINE_H
#define GETLINE_H

#include <stdlib.h> 

#ifdef _WIN32
    typedef long ssize_t;
#else
    #include <sys/types.h> 
#endif


ssize_t custom_getline(char **lineptr, size_t *n, const char *source);

#endif 