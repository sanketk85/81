
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <semaphore.h>

struct data
{
    sem_t p_to_c;
    sem_t c_to_p;

    char parent_msg[100];
    char child_msg[100];
};

int main()
{
    int shmid;
    struct data *ptr;
    pid_t pid;

    shmid = shmget(IPC_PRIVATE, sizeof(struct data), IPC_CREAT | 0666);

    if (shmid == -1)
    {
        perror("Shared memory creation failed");
        return 1;
    }

    ptr = (struct data *)shmat(shmid, NULL, 0);

    if (ptr == (void *)-1)
    {
        perror("Shared memory attachment failed");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    if (sem_init(&ptr->p_to_c, 1, 0) == -1)
    {
        perror("Semaphore creation failed");
        shmdt(ptr);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    if (sem_init(&ptr->c_to_p, 1, 0) == -1)
    {
        perror("Semaphore creation failed");
        sem_destroy(&ptr->p_to_c);
        shmdt(ptr);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    printf("Enter message from parent: ");
    fflush(stdout);

    fgets(ptr->parent_msg, sizeof(ptr->parent_msg), stdin);
    ptr->parent_msg[strcspn(ptr->parent_msg, "\n")] = '\0';

    pid = fork();

    if (pid == 0)
    {
        sem_wait(&ptr->p_to_c);

        printf("\nChild received: %s\n", ptr->parent_msg);

        printf("Enter reply from child: ");
        fflush(stdout);

        fgets(ptr->child_msg, sizeof(ptr->child_msg), stdin);
        ptr->child_msg[strcspn(ptr->child_msg, "\n")] = '\0';

        sem_post(&ptr->c_to_p);

        shmdt(ptr);
        _exit(0);
    }

    else if (pid > 0)
    {
        sem_post(&ptr->p_to_c);

        sem_wait(&ptr->c_to_p);

        printf("\nParent received: %s\n", ptr->child_msg);

        wait(NULL);

        sem_destroy(&ptr->p_to_c);
        sem_destroy(&ptr->c_to_p);

        shmdt(ptr);
        shmctl(shmid, IPC_RMID, NULL);
    }

    else
    {
        perror("Fork failed");

        sem_destroy(&ptr->p_to_c);
        sem_destroy(&ptr->c_to_p);

        shmdt(ptr);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    return 0;
}
