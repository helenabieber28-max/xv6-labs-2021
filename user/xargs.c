// How does the shell do when it sees the "|" cmd1 | cmd2
// pseudo-code implentation
//  int p[2];
//  pipe(p);
//  int pid1 = fork();
//  subprocess 1
//  if(pid1 == 0){
//      close(1);(release the space fd = 1)
//      dup(p[1]);(redirect)
//      close p[0];
//      exec(cmd1, argv1);
//      close(p[1]);
//      exit(1);

// }
// int pid2 = fork();
// subprocess 2
// if(pid2 == 0){
//     close(0);
//     dup(p[0]);
//     close(p[1]);
//     exec(cmd2, argv2);
//     close(p[0]);
//     exit(1);
// }
// parent
// close(p[0]);
// close(p[1]);
// wait(0);
// wait(0);
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        fprintf(2, "usage: xargs command [args...]\n");
        exit(1);
    }
    char *buf[MAXARG];
    char line[1024];
    for (int i = 1; i < argc; i++)
    {
        buf[i - 1] = argv[i];
    }
    int base = argc - 1;
    char c;
    int k = 0;
    while (read(0, &c, 1) > 0)
    {
        if (c == '\n')
        {
            line[k] = '\0';
            buf[base] = line;
            buf[base + 1] = 0;
            int pid = fork();
            if (pid == 0)
            {
                exec(buf[0], buf);
                exit(0);
            }
            memset(line, 0, sizeof(line));
            k = 0;
            wait(0);
        }
        else
        {
            line[k] = c;
            k++;
        }
    }
    exit(0);
}