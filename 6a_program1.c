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

    // Create shared memory
    shmid = shmget(KEY, sizeof(struct data), IPC_CREAT | 0666);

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

    // Write process ID
    ptr->pid = getpid();
    ptr->flag = 1;

    printf("Program 1: Writing PID = %d\n", ptr->pid);
    printf("Waiting for Program 2 to read...\n");

    // Wait until Program 2 reads the PID
    while (ptr->flag != 2)
        sleep(1);

    printf("Program 2 has read the PID.\n");

    // Detach shared memory
    shmdt(ptr);

    // Remove shared memory
    shmctl(shmid, IPC_RMID, NULL);

    printf("Shared memory removed successfully.\n");

    return 0;
}
