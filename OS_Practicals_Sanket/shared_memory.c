#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    key_t key = ftok(".", 65);
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    char *data = (char *) shmat(shmid, NULL, 0);

    strcpy(data, "Hello using shared memory");
    printf("Data written: %s\n", data);
    printf("Data read: %s\n", data);

    shmdt(data);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
