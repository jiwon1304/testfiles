#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int global_var = 0;
int* global_ptr = 0;

void signal_handler(int signal) {
    if (signal == SIGSEGV) {
        printf("Caught segmentation fault (SIGSEGV). Recovering...\n");
        global_ptr = &global_var;
        printf("global_ptr reassigned to point to global_var.\n");
    }
}

int main()
{
    signal(SIGSEGV, signal_handler);
    printf("Accessing null pointer...\n");
    *global_ptr = 1; // null pointer dereference
    printf("global_var : %d\n", global_var);
    printf("global_ptr : %p\n", (void*)global_ptr);
    return 0;
}