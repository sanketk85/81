
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int MAX_FILES = 10;
const int TOTAL_BLOCKS = 20;
const int BLOCK_SIZE = 16;

// -1 means End Of File
// -2 means Free Block
const int EOF_BLOCK = -1;
const int FREE_BLOCK = -2;

// Structure representing an Inode
struct Inode {
    int inodeNumber;
    string fileName;
    int fileSize;
    int startBlock;
    bool used;
};

// Simple File System
class FileSystem {

private:
    Inode inodeTable[MAX_FILES];

    // FAT stores the next block number
    int FAT[TOTAL_BLOCKS];

    // Stores actual file contents
    string disk[TOTAL_BLOCKS];

    // Find an existing file
    int findFile(string name) {
        for (int i = 0; i < MAX_FILES; i++) {
            if (inodeTable[i].used &&
                inodeTable[i].fileName == name) {
                return i;
            }
        }
        return -1;
    }

    // Find a free inode
    int findFreeInode() {
        for (int i = 0; i < MAX_FILES; i++) {
            if (!inodeTable[i].used) {
                return i;
            }
        }
        return -1;
    }

    // Get all blocks belonging to a file
    vector<int> getBlocks(int start) {
        vector<int> blocks;
        int current = start;

        while (current != EOF_BLOCK &&
               current != FREE_BLOCK) {
            blocks.push_back(current);
            current = FAT[current];
        }

        return blocks;
    }

    // Allocate blocks and store content
    bool allocateBlocks(string content,
                        vector<int>& allocated) {

        int required =
            (content.size() + BLOCK_SIZE - 1) / BLOCK_SIZE;

        vector<int> available;

        // Find enough free blocks first
        for (int i = 0; i < TOTAL_BLOCKS; i++) {
            if (FAT[i] == FREE_BLOCK) {
                available.push_back(i);
            }

            if ((int)available.size() == required)
                break;
        }

        if ((int)available.size() < required)
            return false;

        // Allocate blocks and create FAT chain
        for (int i = 0; i < required; i++) {
            int block = available[i];

            if (i == required - 1)
                FAT[block] = EOF_BLOCK;
            else
                FAT[block] = available[i + 1];

            int position = i * BLOCK_SIZE;

            disk[block] =
                content.substr(position, BLOCK_SIZE);

            allocated.push_back(block);
        }

        return true;
    }

    // Free all blocks of a file
    void freeBlocks(int start) {
        int current = start;

        while (current != EOF_BLOCK &&
               current != FREE_BLOCK) {

            int next = FAT[current];

            FAT[current] = FREE_BLOCK;
            disk[current] = "";

            current = next;
        }
    }

public:

    // Constructor initializes the file system
    FileSystem() {
        for (int i = 0; i < MAX_FILES; i++) {
            inodeTable[i].inodeNumber = i;
            inodeTable[i].used = false;
            inodeTable[i].fileSize = 0;
            inodeTable[i].startBlock = EOF_BLOCK;
        }

        for (int i = 0; i < TOTAL_BLOCKS; i++) {
            FAT[i] = FREE_BLOCK;
            disk[i] = "";
        }
    }

    // CREATE FILE
    void createFile(string name) {

        if (name.empty()) {
            cout << "Invalid filename!\n";
            return;
        }

        if (findFile(name) != -1) {
            cout << "File already exists!\n";
            return;
        }

        int index = findFreeInode();

        if (index == -1) {
            cout << "Inode table is full!\n";
            return;
        }

        inodeTable[index].fileName = name;
        inodeTable[index].fileSize = 0;
        inodeTable[index].startBlock = EOF_BLOCK;
        inodeTable[index].used = true;

        cout << "File created successfully!\n";
        cout << "Inode Number: " << index << "\n";
    }

    // WRITE FILE
    void writeFile(string name, string content) {

        int index = findFile(name);

        if (index == -1) {
            cout << "File not found!\n";
            return;
        }

        if (content.size() > TOTAL_BLOCKS * BLOCK_SIZE) {
            cout << "Content exceeds disk capacity!\n";
            return;
        }

        // Save old blocks and their data
        int oldStart = inodeTable[index].startBlock;

        vector<int> oldBlocks = getBlocks(oldStart);
        vector<string> oldData;

        for (int i = 0; i < (int)oldBlocks.size(); i++) {
            int block = oldBlocks[i];
            oldData.push_back(disk[block]);
        }

        // Temporarily release old blocks
        freeBlocks(oldStart);

        vector<int> newBlocks;

        // Allocate blocks for new content
        if (!allocateBlocks(content, newBlocks)) {

            // Restore old data if allocation fails
            for (int i = 0; i < (int)oldBlocks.size(); i++) {
                int block = oldBlocks[i];

                if (i == (int)oldBlocks.size() - 1)
                    FAT[block] = EOF_BLOCK;
                else
                    FAT[block] = oldBlocks[i + 1];

                disk[block] = oldData[i];
            }

            cout << "Not enough disk space!\n";
            cout << "Old file content preserved.\n";
            return;
        }

        inodeTable[index].fileSize = content.size();

        if (newBlocks.empty())
            inodeTable[index].startBlock = EOF_BLOCK;
        else
            inodeTable[index].startBlock = newBlocks[0];

        cout << "File written successfully!\n";
        cout << "Blocks allocated: " << newBlocks.size() << "\n";
    }

    // READ FILE
    void readFile(string name) {

        int index = findFile(name);

        if (index == -1) {
            cout << "File not found!\n";
            return;
        }

        int current = inodeTable[index].startBlock;

        string content = "";

        while (current != EOF_BLOCK &&
               current != FREE_BLOCK) {

            content += disk[current];
            current = FAT[current];
        }

        // Display only the actual file size
        content.resize(inodeTable[index].fileSize);

        cout << "\nFile Content:\n";
        cout << content << "\n";
    }

    // DELETE FILE
    void deleteFile(string name) {

        int index = findFile(name);

        if (index == -1) {
            cout << "File not found!\n";
            return;
        }

        freeBlocks(inodeTable[index].startBlock);

        inodeTable[index].used = false;
        inodeTable[index].fileName = "";
        inodeTable[index].fileSize = 0;
        inodeTable[index].startBlock = EOF_BLOCK;

        cout << "File deleted successfully!\n";
    }

    // LIST ALL FILES
    void listFiles() {

        cout << "\n========== FILE LIST ==========\n";

        bool found = false;

        for (int i = 0; i < MAX_FILES; i++) {

            if (inodeTable[i].used) {

                found = true;

                cout << "File Name: "
                     << inodeTable[i].fileName << "\n";

                cout << "Inode Number: "
                     << inodeTable[i].inodeNumber << "\n";

                cout << "File Size: "
                     << inodeTable[i].fileSize
                     << " bytes\n";

                cout << "Start Block: "
                     << inodeTable[i].startBlock << "\n";

                cout << "-----------------------------\n";
            }
        }

        if (!found)
            cout << "No files available!\n";
    }

    // DISPLAY INODE TABLE
    void displayInodes() {

        cout << "\n========== INODE TABLE ==========\n";

        cout << "Inode\tFilename\tSize\tStart Block\n";

        for (int i = 0; i < MAX_FILES; i++) {

            if (inodeTable[i].used) {

                cout << inodeTable[i].inodeNumber << "\t"
                     << inodeTable[i].fileName << "\t\t"
                     << inodeTable[i].fileSize << "\t"
                     << inodeTable[i].startBlock << "\n";
            }
        }
    }

    // DISPLAY FAT TABLE
    void displayFAT() {

        cout << "\n========== FAT TABLE ==========\n";

        cout << "Block\tNext Block\n";

        for (int i = 0; i < TOTAL_BLOCKS; i++) {

            cout << i << "\t";

            if (FAT[i] == FREE_BLOCK)
                cout << "FREE";
            else if (FAT[i] == EOF_BLOCK)
                cout << "EOF";
            else
                cout << FAT[i];

            cout << "\n";
        }
    }
};

// MAIN FUNCTION
int main() {

    FileSystem fs;

    int choice;
    string name, content;

    while (true) {

        cout << "\n========== SIMPLE FILE SYSTEM ==========\n";

        cout << "1. Create File\n";
        cout << "2. Write File\n";
        cout << "3. Read File\n";
        cout << "4. Delete File\n";
        cout << "5. List Files\n";
        cout << "6. Display Inode Table\n";
        cout << "7. Display FAT Table\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore(10000, '\n');

        switch (choice) {

            case 1:
                cout << "Enter filename: ";
                getline(cin, name);

                fs.createFile(name);
                break;

            case 2:
                cout << "Enter filename: ";
                getline(cin, name);

                cout << "Enter content: ";
                getline(cin, content);

                fs.writeFile(name, content);
                break;

            case 3:
                cout << "Enter filename: ";
                getline(cin, name);

                fs.readFile(name);
                break;

            case 4:
                cout << "Enter filename: ";
                getline(cin, name);

                fs.deleteFile(name);
                break;

            case 5:
                fs.listFiles();
                break;

            case 6:
                fs.displayInodes();
                break;

            case 7:
                fs.displayFAT();
                break;

            case 8:
                cout << "Exiting File System...\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}
