#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void filter(int p)
{
    int num; // int type takes of 4 bytes space!!
    if (read(p, &num, 4) == 0)
    {
        close(p);
        return;
    }
    else
    {
        printf("prime %d\n", num);
        int q[2];
        pipe(q);
        int pid = fork();
        if (pid > 0)
        {
            close(q[0]);
            int nums;
            while (read(p, &nums, 4) > 0)
            {
                if (nums % num != 0)
                {
                    write(q[1], &nums, 4);
                }
            }
            close(q[1]);
            wait(0);
            exit(0);
        }
        else
        {
            close(q[1]);
            filter(q[0]);
            close(q[0]);
            exit(0);
        }
    }
}

int main(int argc, char **argv)
{
    int p[2];
    pipe(p);
    int pid = fork();
    if (pid > 0)
    {
        close(p[0]);
        for (int i = 2; i < 35; i++)
        {
            write(p[1], &i, 4);
        }
        close(p[1]);
        wait(0);
        exit(0);
    }
    else
    {
        close(p[1]);
        filter(p[0]);
        close(p[0]);
        exit(0);
    }
}