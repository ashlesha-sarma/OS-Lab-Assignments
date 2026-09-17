#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* This is the function the new thread will run. Its signature must
   match void *fn(void *arg), as required by pthread_create(). */
void *print_hello(void *arg)
{
    printf("HELLO WORLD\n");

    pthread_exit(NULL);
}

int main(void)
{
    pthread_t tid;
    int rc;

    /* pthread_create() creates a new user-level (POSIX) thread.
       Arguments:
         &tid        - where the new thread's ID will be stored
         NULL        - default thread attributes
         print_hello - the function the new thread will execute
         NULL        - argument passed to print_hello (none needed here)
    */
    rc = pthread_create(&tid, NULL, print_hello, NULL);

    if (rc) {
        printf("Error: pthread_create() returned %d\n", rc);
        exit(1);
    }

    pthread_exit(NULL);

    return 0;
}
