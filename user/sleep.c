#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int num, char **argvs)
{
    if (num < 2)
    {
        printf("usage: sleep <ticks>\n");
    }
    sleep(atoi(argvs[1]));
    exit(0);
}