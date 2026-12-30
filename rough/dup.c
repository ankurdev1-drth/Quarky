#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    int fd = open("a.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror("open"); return 1; }
    dup2(fd, STDOUT_FILENO);
    close(fd);
    printf("this goes into the file\n");
    return 0;
}

