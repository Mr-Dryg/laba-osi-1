#include "include/string.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

typedef struct
{
    pid_t pid;
    int pipe[2];
} Child;

Child get_child(int fd)
{
    Child cp;

    int status = pipe(cp.pipe);
    if (status == -1)
    {
        perror("Pipe creation failed");
        exit(1);
    }

    pid_t pid = fork();
    if (pid < 0)
    {
        perror("Fork failed");
        close(fd);
        close(cp.pipe[0]);
        close(cp.pipe[1]);
        exit(1);
    }
    else if (pid == 0)
    {
        close(cp.pipe[1]);

        status = dup2(cp.pipe[0], 0);
        if (status == -1)
        {
            perror("Dup2 stdin failed");
            close(cp.pipe[0]);
            close(fd);
            exit(1);
        }
        close(cp.pipe[0]);

        status = dup2(fd, 1);
        if (status == -1) {
            perror("Dup2 stdout failed");
            close(fd);
            exit(1);
        }
        close(fd);

        int s = execl("./child", "child", NULL);
        if (s == -1)
        {
            perror("Execve failed");
            exit(1);
        }
    }
    else
    {
        cp.pid = pid;
        close(cp.pipe[0]);
        close(fd);
    }

    return cp;
}

int open_file(const char * file)
{
    int fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, S_IRWXU);
    if (fd == -1)
    {
        fprintf(stderr, "Open file \"%s\" failed: ", file);
        perror(NULL);
        exit(1);
    }
    return fd;
}

int main()
{
    srand(time(NULL));

    Child children[2];
    String* filename = creat_string();
    for (int i = 0; i < 2; i++)
    {
        printf("Write filename for child %d:\n", i + 1);
        read_input(filename);
        int fd = open_file(filename->data);

        children[i] = get_child(fd);
    }
    destroy_string(filename);


    int good_end = 1;
    String* word = creat_string();
    printf("Write text:\n");
    while (read_input(word) != EOF)
    {
        word->data[word->length] = '\n';
        Child cp = children[(rand() % 100 < 80) ? 0 : 1];
        ssize_t n = write(cp.pipe[1], word->data, word->length + 1);
        if (n == -1 || n != word->length + 1)
        {
            perror("Write in pipe faild");
            good_end = 0;
            break;
        }
    }
    destroy_string(word);


    close(children[0].pipe[1]);
    close(children[1].pipe[1]);

    waitpid(children[0].pid, NULL, 0);
    waitpid(children[1].pid, NULL, 0);

    if (good_end)
        return 0;
    else
        return 1;
}