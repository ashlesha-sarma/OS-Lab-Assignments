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

int main(int argc, char *argv[])
{
    int msqid;
    key_t key;
    struct message msg;

    if (argc != 2)
    {
        printf("Usage: %s \"message\"\n", argv[0]);
        exit(1);
    }

    key = ftok(".", 'A');

    if (key == -1)
    {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, 0666);

    if (msqid == -1)
    {
        perror("msgget");
        exit(1);
    }

    fprintf(stderr, "Message Queue ID: %d\n", msqid);

    msg.mtype = 1;
    strcpy(msg.mtext, argv[1]);

    if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1)
    {
        perror("msgsnd");
        exit(1);
    }

    printf("Client sent: %s\n", msg.mtext);

    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0) == -1)
    {
        perror("msgrcv");
        exit(1);
    }

    printf("Client received: %s\n", msg.mtext);

    return 0;
}