#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

struct message
{
    long mtype;
    char mtext[100];
};

int main()
{
    int msqid;
    key_t key;
    struct message msg;

    key = ftok(".", 'A');

    if (key == -1)
    {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, 0666 | IPC_CREAT);

    if (msqid == -1)
    {
        perror("msgget");
        exit(1);
    }

    fprintf(stderr, "Message Queue ID: %d\n", msqid);

    printf("Server waiting for message...\n");

    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1)
    {
        perror("msgrcv");
        exit(1);
    }

    printf("Server received: %s\n", msg.mtext);

    msg.mtype = 2;
    strcpy(msg.mtext, "Message received by server.");

    if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1)
    {
        perror("msgsnd");
        exit(1);
    }

    printf("Server sent reply.\n");

    if (msgctl(msqid, IPC_RMID, NULL) == -1)
    {
        perror("msgctl");
        exit(1);
    }

    return 0;
}