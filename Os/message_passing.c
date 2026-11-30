
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

struct message
{
    long type;
    char text[100];
};

int main()
{
    int msgid;
    pid_t pid;
    struct message msg;

    msgid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);

    if (msgid == -1)
    {
        perror("Message queue creation failed");
        return 1;
    }

    printf("Enter message from parent: ");
    fflush(stdout);

    if (fgets(msg.text, sizeof(msg.text), stdin) == NULL)
    {
        printf("Message input failed\n");
        msgctl(msgid, IPC_RMID, NULL);
        return 1;
    }

    msg.text[strcspn(msg.text, "\n")] = '\0';

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        msgctl(msgid, IPC_RMID, NULL);
        return 1;
    }

    if (pid == 0)
    {
        if (msgrcv(msgid, &msg, sizeof(msg.text), 1, 0) == -1)
        {
            perror("Message receiving failed");
            _exit(1);
        }

        printf("\nChild received: %s\n", msg.text);
        fflush(stdout);

        printf("Enter reply from child: ");
        fflush(stdout);

        if (fgets(msg.text, sizeof(msg.text), stdin) == NULL)
        {
            printf("Reply input failed\n");
            _exit(1);
        }

        msg.text[strcspn(msg.text, "\n")] = '\0';

        msg.type = 2;

        if (msgsnd(msgid, &msg, strlen(msg.text) + 1, 0) == -1)
        {
            perror("Message sending failed");
            _exit(1);
        }

        _exit(0);
    }

    else
    {
        msg.type = 1;

        if (msgsnd(msgid, &msg, strlen(msg.text) + 1, 0) == -1)
        {
            perror("Message sending failed");
            wait(NULL);
            msgctl(msgid, IPC_RMID, NULL);
            return 1;
        }

        if (msgrcv(msgid, &msg, sizeof(msg.text), 2, 0) == -1)
        {
            perror("Reply receiving failed");
            wait(NULL);
            msgctl(msgid, IPC_RMID, NULL);
            return 1;
        }

        printf("\nParent received: %s\n", msg.text);

        wait(NULL);

        msgctl(msgid, IPC_RMID, NULL);
    }

    return 0;
}
