#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

struct message {
    long type;
    char text[100];
};

int main() {
    key_t key = ftok(".", 65);
    int id = msgget(key, 0666 | IPC_CREAT);
    struct message msg;

    msg.type = 1;
    strcpy(msg.text, "Hello through message queue");

    msgsnd(id, &msg, sizeof(msg.text), 0);
    printf("Message sent: %s\n", msg.text);

    msgrcv(id, &msg, sizeof(msg.text), 1, 0);
    printf("Message received: %s\n", msg.text);

    msgctl(id, IPC_RMID, NULL);
    return 0;
}
