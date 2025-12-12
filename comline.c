//---------------------------------------------------------------------
//This is a project that implements a simplified command line system   |
//Collaboators: Jaedin Allison and Patrick Elhajj                      |
//                                                                     |
//                                                                     |
//---------------------------------------------------------------------

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BLOCK_SIZE 512
#define TOTAL_BLOCKS 100
#define FREEMAP_BLOCKS 10
#define MAX_FILENAME 100

// Simulated disk
char disk[TOTAL_BLOCKS][BLOCK_SIZE];

// Free map: 0 = free, 1 = allocated
int freeMap[TOTAL_BLOCKS];

// File table: stores filenames indexed by block number
char fileTable[TOTAL_BLOCKS][MAX_FILENAME];

// --------------------------------------------------
// Utility Functions
// --------------------------------------------------

//Allows us to simulate the storage space where the file system woould create/write/delete files
void saveFreeMapToDisk() {
    memcpy(disk, freeMap, FREEMAP_BLOCKS * BLOCK_SIZE);
}

void loadFreeMapFromDisk() {
    memcpy(freeMap, disk, FREEMAP_BLOCKS * BLOCK_SIZE);
}

void clearFileTable() {
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        fileTable[i][0] = '\0';
    }
}

void formatDisk() {
    printf("Formatting disk...\n");

    // Clear disk
    for (int i = 0; i < TOTAL_BLOCKS; i++)
        memset(disk[i], 0, BLOCK_SIZE);

    // Reset free map: first 10 blocks reserved = allocated
    for (int i = 0; i < TOTAL_BLOCKS; i++)
        freeMap[i] = (i < FREEMAP_BLOCKS) ? 1 : 0;

    // Save free map to disk
    saveFreeMapToDisk();

    // Clear file table
    clearFileTable();

    printf("Disk formatted successfully. FreeMap blocks 0-9 are now allocated.\n");
}

int findFreeBlock() {
    for (int i = FREEMAP_BLOCKS; i < TOTAL_BLOCKS; i++) {
        if (freeMap[i] == 0)
            return i;
    }
    return -1; // no space
}

int findFileBlock(const char *filename) {
    for (int i = FREEMAP_BLOCKS; i < TOTAL_BLOCKS; i++) {
        if (strcmp(fileTable[i], filename) == 0)
            return i;
    }
    return -1;
}

// --------------------------------------------------
// File System Actions
// --------------------------------------------------

//File Creation Function
void createFile(const char *filename) {
    if (findFileBlock(filename) != -1) {
        printf("Error: File '%s' already exists.\n", filename);
        return;
    }

    int block = findFreeBlock();
    if (block == -1) {
        printf("Error: No free blocks available.\n");
        return;
    }

    freeMap[block] = 1;
    strcpy(fileTable[block], filename);

    saveFreeMapToDisk();

    printf("File '%s' created successfully at block %d.\n", filename, block);
}
//File Write Function
void writeFile(const char *filename) {
    int block = findFileBlock(filename);
    if (block == -1) {
        printf("Error: File '%s' not found.\n", filename);
        return;
    }

    printf("Enter content to write (max 255 bytes): ");

    char input[256];
    fgets(input, sizeof(input), stdin);

    // Remove the trailing newline
    input[strcspn(input, "\n")] = '\0';

    // Write to disk
    memset(disk[block], 0, BLOCK_SIZE);
    strncpy(disk[block], input, BLOCK_SIZE - 1);

    printf("Data written to '%s'.\n", filename);
}

//File Reading Function
void readFile(const char *filename) {
    int block = findFileBlock(filename);
    if (block == -1) {
        printf("Error: File '%s' not found.\n", filename);
        return;
    }

    printf("--- Content of '%s' ---\n", filename);
    printf("%s\n", disk[block]);
}
//Delete File Function
void deleteFile(const char *filename) {
    int block = findFileBlock(filename);
    if (block == -1) {
        printf("Error: File '%s' not found.\n", filename);
        return;
    }

    freeMap[block] = 0;
    fileTable[block][0] = '\0';
    memset(disk[block], 0, BLOCK_SIZE);

    saveFreeMapToDisk();

    printf("File '%s' deleted successfully.\n", filename);
}
//LS Function
void listFiles() {
    printf("--- Files on disk ---\n");
    for (int i = FREEMAP_BLOCKS; i < TOTAL_BLOCKS; i++) {
        if (fileTable[i][0] != '\0')
            printf("- %s\n", fileTable[i]);
    }
    printf("---------------------\n");
}

// --------------------------------------------------
// Main Command Loop
// --------------------------------------------------

int main() {
    formatDisk(); // auto-format at startup

    printf("Loading file table from disk...\n");
    loadFreeMapFromDisk();
    printf("File table loaded successfully.\n\n");

    printf("Welcome to the simple file system simulator.\n");
    printf("Available commands:\n");
    printf("--> format\n");
    printf("--> create <filename>\n");
    printf("--> read <filename>\n");
    printf("--> write <filename>\n");
    printf("--> delete <filename>\n");
    printf("--> ls\n");
    printf("--> exit\n\n");

    char command[256];

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);

        char *cmd = strtok(command, " \n");
        char *arg = strtok(NULL, " \n");

        if (!cmd) continue;

        if (strcmp(cmd, "exit") == 0) {
            printf("Exiting file system simulator.\n"); //Attempted to use case, if statetment functioned better with 
            break;                                      //little to no errors
        }
        else if (strcmp(cmd, "format") == 0) {
            formatDisk();
        }
        else if (strcmp(cmd, "create") == 0) {
            if (!arg) printf("Error: Missing filename.\n");
            else createFile(arg);
        }
        else if (strcmp(cmd, "read") == 0) {
            if (!arg) printf("Error: Missing filename.\n");
            else readFile(arg);
        }
        else if (strcmp(cmd, "write") == 0) {
            if (!arg) printf("Error: Missing filename.\n");
            else writeFile(arg);
        }
        else if (strcmp(cmd, "delete") == 0) {
            if (!arg) printf("Error: Missing filename.\n");
            else deleteFile(arg);
        }
        else if (strcmp(cmd, "ls") == 0) {
            listFiles();
        }
        else {
            printf("Unknown command.\n");
        }
    }

    return 0;
}
