#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>

int main()
{
    int fd;
    char buffer[100];
    ssize_t n;

    struct flock lock = {0};

    // Step 1: Open file
    fd = open("data.txt", O_RDWR);

    if (fd == -1)
    {
        perror("Error opening file");
        exit(1);
    }

    // Step 2: Initialize lock structure
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;

    // Step 3: Acquire lock
    printf("Process %d requesting lock...\n", getpid());

    if (fcntl(fd, F_SETLKW, &lock) == -1)
    {
        perror("Lock failed");
        close(fd);
        exit(1);
    }

    printf("Process %d acquired lock!\n", getpid());

    // Step 4: Read file
    printf("Reading file...\n");

    while ((n = read(fd, buffer, sizeof(buffer)-1)) > 0)
    {
        buffer[n]='\0';
        printf("%s\n", buffer);
    }

    if (n == -1)
    {
        perror("Read failed");
    }
    
    // Optional delay to demonstrate locking
    sleep(5);

    // Step 5: Release lock
    lock.l_type = F_UNLCK;

    if (fcntl(fd, F_SETLK, &lock) == -1)
    {
        perror("Unlock failed");
    }
    else
    {
        printf("\nLock released by process %d\n", getpid());
    }

    // Step 6: Close file
    close(fd);

    return 0;
}
