#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        cout << "Process creation failed\n";
    } else if (pid == 0) {
        cout << "Child process is running\n";
    } else {
        wait(NULL);
        cout << "Parent process: child has finished\n";
    }
    return 0;
}
