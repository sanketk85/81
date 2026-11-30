#include <iostream>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>
using namespace std;

int main() {
    int p1[2], p2[2];
    char buffer[100];
    pipe(p1); // child to parent
    pipe(p2); // parent to child

    pid_t pid = fork();

    if (pid == 0) {
        close(p1[0]);
        close(p2[1]);
        write(p1[1], "Hello Parent", 13);
        read(p2[0], buffer, sizeof(buffer));
        cout << "Child received: " << buffer << endl;
        close(p1[1]);
        close(p2[0]);
    } else if (pid > 0) {
        close(p1[1]);
        close(p2[0]);
        read(p1[0], buffer, sizeof(buffer));
        cout << "Parent received: " << buffer << endl;
        write(p2[1], "Hello Child", 12);
        close(p1[0]);
        close(p2[1]);
        wait(NULL);
    }
    return 0;
}
