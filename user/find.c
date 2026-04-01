#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

char *basename(char *path) // extract the base filename in the last catalog
{
    char *p;
    for (p = path + strlen(path); p >= path && *p != '/'; p--)
    {
    }
    p++;
    return p;
}
void Find(char *path, char *target) // recursive Find function
{
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;
    if ((fd = open(path, 0)) < 0)
    {
        fprintf(2, "ls: cannot open %s\n", path);
        return;
    }

    if (fstat(fd, &st) < 0)
    {
        fprintf(2, "ls: cannot stat %s\n", path);
        close(fd);
        return;
    }
    switch (st.type)
    {
    case T_FILE:
        char *base = basename(path);
        if (strcmp(base, target) == 0)
        {
            printf("%s\n", path);
        }
        close(fd);
        return;

    case T_DIR:
        if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf)
        {
            printf("ls: path too long\n");
            break;
        }
        strcpy(buf, path);
        p = buf + strlen(buf);
        *p++ = '/';
        while (read(fd, &de, sizeof(de)) == sizeof(de)) // length of de : 14(fixed)
        {
            if (de.inum == 0)
                continue;
            if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            {
                continue;
            }
            memmove(p, de.name, DIRSIZ);
            p[DIRSIZ] = 0;
            if (stat(buf, &st) < 0)
            {
                printf("ls: cannot stat %s\n", buf);
                continue;
            }
            Find(buf, target);
        }
        break;
    }
    close(fd);
    return;
}

int main(int argc, char **argv) //"." means that we are searching the catalog right here.
{
    if (argc < 3)
    {
        printf("Nothing to find");
        exit(1);
    }
    Find(argv[1], argv[2]);
    exit(0);
}