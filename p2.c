
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int fd1, fd2, n;
    char buf[1000];
    DIR *d;
    struct dirent *e;

    if (argc < 2)
    {
        printf("Invalid arguments\n");
        return 1;
    }

    if (strcmp(argv[1], "ls") == 0)
    {
        d = opendir(".");
        while ((e = readdir(d)) != NULL)
            printf("%s\n", e->d_name);
        closedir(d);
    }

    else if (strcmp(argv[1], "cp") == 0)
    {
        fd1 = open(argv[2], O_RDONLY);
        fd2 = open(argv[3], O_WRONLY | O_CREAT | O_TRUNC, 0644);

        while ((n = read(fd1, buf, sizeof(buf))) > 0)
            write(fd2, buf, n);

        close(fd1);
        close(fd2);
    }

    else if (strcmp(argv[1], "rm") == 0)
    {
        unlink(argv[2]);
    }

    else if (strcmp(argv[1], "mv") == 0)
    {
        rename(argv[2], argv[3]);
    }

    else
        printf("Invalid command\n");

    return 0;
}
