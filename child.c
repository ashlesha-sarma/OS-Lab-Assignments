#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    printf("\nEXECUTED PROGRAM\n");
    printf("Program name = %s\n", argv[0]);
    printf("Argument = %s\n", argv[1]);
    printf("PID          = %d\n", getpid());

    return 0;
}