#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define KEY 1234

struct data {
    int pid;
    int flag;
};

int main()
{
    int shmid;
    struct data *ptr;

    // Access existing shared memory
    shmid = shmget(KEY, sizeof(struct data), 0666);

    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory
    ptr = (struct data *)shmat(shmid, NULL, 0);

    if (ptr == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    // Wait until Program 1 writes the PID
    while (ptr->flag != 1)
        sleep(1);

    // Read PID
    printf("Program 2: Reading PID = %d\n", ptr->pid);

    // Inform Program 1 that reading is complete
    ptr->flag = 2;

    // Detach shared memory
    shmdt(ptr);

    return 0;
}
