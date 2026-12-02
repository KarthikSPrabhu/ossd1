#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
pid_t pid;
pid = fork();
if (pid < 0)
{
printf("Fork Failed\n");
}
else if (pid == 0)
{
printf("Child Process\n");
printf("Child PID: %d\n", getpid());
execlp("ls", "ls", NULL);
}
else
{
printf("Parent Process\n");
printf("Parent PID: %d\n", getpid());
wait(NULL);
printf("Child Process Completed\n");
}
return 0;
}