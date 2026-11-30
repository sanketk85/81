#include <iostream>
#include <map>
using namespace std;

// Simple demonstration of an inode-style file table
struct Inode {
    string name;
    string data;
};

int main() {
    map<int, Inode> inodeTable;
    int nextInode = 1, choice;

    do {
        cout << "\n1.Create file  2.Read file  3.Delete file  4.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Inode f;
            cout << "File name: "; cin >> f.name;
            cout << "File data: "; cin.ignore(); getline(cin, f.data);
            inodeTable[nextInode] = f;
            cout << "File created. Inode number: " << nextInode++ << endl;
        } else if (choice == 2) {
            int id;
            cout << "Inode number: "; cin >> id;
            if (inodeTable.count(id))
                cout << inodeTable[id].name << ": " << inodeTable[id].data << endl;
            else cout << "File not found\n";
        } else if (choice == 3) {
            int id;
            cout << "Inode number: "; cin >> id;
            if (inodeTable.erase(id)) cout << "File deleted\n";
            else cout << "File not found\n";
        }
    } while (choice != 4);

    return 0;
}
