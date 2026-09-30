#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
    int fd;
    char buffer[1000];
    int n;

    struct flock lock;

    fd = open("data.txt", O_RDWR);

    if (fd == -1)
    {
        perror("open");
        exit(1);
    }

    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    lock.l_pid = getpid();

    printf("Process %d is waiting for the lock...\n", getpid());

    if (fcntl(fd, F_SETLKW, &lock) == -1)
    {
        perror("fcntl");
        close(fd);
        exit(1);
    }

    printf("Process %d got the lock.\n", getpid());

    lseek(fd, 0, SEEK_SET);

    n = read(fd, buffer, sizeof(buffer) - 1);

    if (n == -1)
    {
        perror("read");
        exit(1);
    }

    buffer[n] = '\0';

    printf("File contents:\n%s\n", buffer);

    printf("Process %d is holding the lock for 10 seconds...\n", getpid());
    sleep(10);

    lock.l_type = F_UNLCK;

    if (fcntl(fd, F_SETLK, &lock) == -1)
    {
        perror("fcntl");
        close(fd);
        exit(1);
    }

    printf("Process %d released the lock.\n", getpid());

    close(fd);

    return 0;
}