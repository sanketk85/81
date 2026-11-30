
#include <iostream>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main()
{
    int pipe1[2];   
    int pipe2[2];   

    pid_t pid;

    const char child_msg[] =
        "Hello Parent, data sent from Child";

    const char parent_msg[] =
        "Hello Child, data sent from Parent";

    char buffer[100] = {0};

   
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1)
    {
        perror("pipe");
        return 1;
    }

    
    pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)   // CHILD PROCESS
    {
        // Close unused ends
        close(pipe1[0]);
        close(pipe2[1]);

        // Send data to Parent
        write(pipe1[1], child_msg, strlen(child_msg) + 1);

        cout << "Child: Data sent to Parent." << endl;

        // Receive data from Parent
        memset(buffer, 0, sizeof(buffer));
        read(pipe2[0], buffer, sizeof(buffer));

        cout << "Child: Received from Parent: "
             << buffer << endl;

        // Close pipes
        close(pipe1[1]);
        close(pipe2[0]);

        exit(0);
    }
    else   // PARENT PROCESS
    {
        // Close unused ends
        close(pipe1[1]);
        close(pipe2[0]);

        // Receive data from Child
        memset(buffer, 0, sizeof(buffer));
        read(pipe1[0], buffer, sizeof(buffer));

        cout << "Parent: Received from Child: "
             << buffer << endl;

        // Send data to Child
        write(pipe2[1], parent_msg,
              strlen(parent_msg) + 1);

        cout << "Parent: Data sent to Child." << endl;

        // Close pipes
        close(pipe1[0]);
        close(pipe2[1]);

        // Wait for child to finish
        wait(NULL);
    }

    return 0;
}
