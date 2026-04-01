#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char **argv)
{
    int p1[2]; // parent to child
    int p2[2]; // child to parent
    pipe(p1);
    pipe(p2);
    int pid = fork(); // create a new process, it has 2 pipelines and 4 ports
    if (pid > 0)
    {
        close(p1[0]); // parent only receives messages from p2[0] and only sends messages in p1[1]
        close(p2[1]);
        char send = 'A';
        char receive;
        write(p1[1], &send, 1);
        if (read(p2[0], &receive, 1) == 1)
        {
            printf("%d: received pong\n", getpid());
        }
        close(p1[1]);
        close(p2[0]);
        exit(0);
    }
    else
    {
        close(p1[1]);
        close(p2[0]);
        char send = 'A';
        char receive;
        if (read(p1[0], &receive, 1) == 1)
        {
            printf("%d: received ping\n", getpid());
            write(p2[1], &send, 1); // write after printf!!!
        }
        close(p1[0]);
        close(p2[1]);
        exit(0);
    }
}