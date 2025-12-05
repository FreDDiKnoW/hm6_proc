#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "c_list.h"

void child_process(int read_fd) {
    c_list* list = create_list(10);
    char type;
    
    while (read(read_fd, &type, 1) > 0) {
        if (type == 'i') {
            int val;
            read(read_fd, &val, sizeof(int));
            append_list(list, "d", val);
        } else if (type == 'f') {
            float val;
            read(read_fd, &val, sizeof(float));
            append_list(list, "f", val);
        } else if (type == 's') {
            int len;
            read(read_fd, &len, sizeof(int));
            char buffer[256];
            read(read_fd, buffer, len);
            buffer[len] = '\0';
            append_list(list, "s", buffer);
        }
    }
    
    printf("\n[Child] Received all data. List content:\n");
    print_list(list);
    
    printf("[Child] Testing get_element by index:\n");
    for(size_t i=0; i<get_list_size(list); i++) {
        void* el = get_element(list, i);
        int t = get_element_type(list, i);
        printf("Index %zu = ", i);
        if (t == 0) printf("%d\n", *(int*)el);
        else if (t == 1) printf("%f\n", *(float*)el);
        else if (t == 2) printf("%s\n", (char*)el);
    }

    free_list(list);
    close(read_fd);
    exit(0);
}

int main() {
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork(); 

    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Child process
        close(pipe_fd[1]); 
        child_process(pipe_fd[0]);
    } else {
        // Parent process
        close(pipe_fd[0]); 
        
        printf("[Parent] Enter data (format: '42', '3.14', 'hello'). Type 'q' to finish:\n");
        
        char buffer[256];
        while (1) {
            printf("> ");
            if (!fgets(buffer, sizeof(buffer), stdin)) break;
            
            buffer[strcspn(buffer, "\n")] = 0;

            if (strcmp(buffer, "q") == 0) break;

            char* endptr;
            long i_val = strtol(buffer, &endptr, 10);
            
            if (*endptr == '\0') { 
                char type = 'i';
                int val = (int)i_val;
                write(pipe_fd[1], &type, 1);
                write(pipe_fd[1], &val, sizeof(int));
            } else {
                float f_val = strtof(buffer, &endptr);
                if (*endptr == '\0') { // Це float
                    char type = 'f';
                    write(pipe_fd[1], &type, 1);
                    write(pipe_fd[1], &f_val, sizeof(float));
                } else { // Це рядок
                    char type = 's';
                    int len = strlen(buffer);
                    write(pipe_fd[1], &type, 1);
                    write(pipe_fd[1], &len, sizeof(int));
                    write(pipe_fd[1], buffer, len);
                }
            }
        }
        
        printf("[Parent] Finished input. Waiting for child...\n");
        close(pipe_fd[1]); 
        wait(NULL); 
    }

    return 0;
}