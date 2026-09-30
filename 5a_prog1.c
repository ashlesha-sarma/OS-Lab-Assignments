#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>

int main()
{
    int fd;
    char buffer[100];

    mknod("myfifo", S_IFIFO | 0666, 0);

    printf("Program1: FIFO created.\n");
    printf("Program1: Waiting for Program2...\n");

    fd = open("myfifo", O_RDONLY);

    if (fd == -1)
    {
        perror("open");
        exit(1);
    }

    read(fd, buffer, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    printf("Program1 received: %s\n", buffer);

    close(fd);

    fd = open("myfifo", O_WRONLY);

    if (fd == -1)
    {
        perror("open");
        exit(1);
    }

    strcpy(buffer, "ACKNOWLEDGEMENT");

    write(fd, buffer, strlen(buffer) + 1);

    printf("Program1: Acknowledgement sent.\n");

    close(fd);

    return 0;
}