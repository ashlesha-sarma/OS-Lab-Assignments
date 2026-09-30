#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int fd;
    char buffer[100];

    if (argc != 2)
    {
        printf("Usage: %s \"message\"\n", argv[0]);
        exit(1);
    }

    fd = open("myfifo", O_WRONLY);

    if (fd == -1)
    {
        perror("open");
        exit(1);
    }

    write(fd, argv[1], strlen(argv[1]) + 1);

    printf("Program2 sent: %s\n", argv[1]);

    close(fd);

    fd = open("myfifo", O_RDONLY);

    if (fd == -1)
    {
        perror("open");
        exit(1);
    }

    read(fd, buffer, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    printf("Program2 received: %s\n", buffer);

    close(fd);

    return 0;
}