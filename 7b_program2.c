#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <unistd.h>

#define SHMKEY 1234
#define SEMKEY 5678

struct shared {
    char message[100];
    volatile int turn;
    int ready;
    int finished;
};

union semun {
    int val;
};

int main()
{
    int shmid, semid;
    int my = 1, other = 0;
    struct shared *shm;

    /* Access existing shared memory */
    shmid = shmget(SHMKEY, sizeof(struct shared), 0666);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shm = (struct shared *)shmat(shmid, NULL, 0);

    if (shm == (void *)-1) {
        perror("shmat");
        return 1;
    }

    /* Access existing semaphores */
    semid = semget(SEMKEY, 2, 0666);

    if (semid == -1) {
        perror("semget");
        shmdt(shm);
        return 1;
    }

    /* Wait until program1 initializes shared memory */
    while (shm->ready != 1);

    printf("Program 2 started.\n");

    /* Busy-Wait Lock */
    semctl(semid, my, SETVAL, 1);

    while (semctl(semid, other, GETVAL) == 1) {

        if (shm->turn != my) {

            semctl(semid, my, SETVAL, 0);

            while (shm->turn != my);

            semctl(semid, my, SETVAL, 1);
        }
    }

    /* Critical Section */
    printf("\nProgram 2 entered critical section.\n");
    printf("Shared memory content: %s\n", shm->message);

    shm->turn = other;
    shm->finished++;

    printf("Program 2 leaving critical section.\n");

    /* Release semaphore B */
    semctl(semid, my, SETVAL, 0);

    if (shm->finished == 2) {
        semctl(semid, 0, IPC_RMID);
        shmctl(shmid, IPC_RMID, NULL);
    }

    shmdt(shm);

    return 0;
}
