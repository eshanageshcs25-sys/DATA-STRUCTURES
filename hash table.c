#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100
#define EMPTY -1
int hashTable[MAX_SIZE];
int m;
void initializeTable() {
    for (int i = 0; i < m; i++) {
        hashTable[i] = EMPTY;
    }
}
int hashFunction(int key) {
    return key % m;
}
void insertKey(int key) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;
    while (hashTable[index] != EMPTY) {
        if (hashTable[index] == key) {
            printf("Duplicate key %04d ignored.\n", key);
            return;
        }
        i++;
        if (i == m) {
            printf("Hash Table Overflow! Cannot insert key %04d.\n", key);
            return;
        }
        index = (originalIndex + i) % m;
    }
    hashTable[index] = key;
    if (i == 0) {
        printf("Key %04d inserted at address %02d.\n", key, index);
    } else {
        printf("Collision occurred! Key %04d inserted at address %02d (probed %d time(s)).\n", key, index, i);
    }
}
void searchKey(int key) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;
    while (hashTable[index] != EMPTY && i < m) {
        if (hashTable[index] == key) {
            printf("Key %04d found at memory address %02d.\n", key, index);
            return;
        }
        i++;
        index = (originalIndex + i) % m;
    }
    printf("Key %04d not found in the Hash Table.\n", key);
}
void displayTable() {
    printf("\n--- Hash Table (HT) Contents ---\n");
    printf("Address (L)\tEmployee Key (K)\n");
    printf("--------------------------------\n");
    for (int i = 0; i < m; i++) {
        if (hashTable[i] != EMPTY) {
            printf("    %02d\t\t    %04d\n", i, hashTable[i]);
        } else {
            printf("    %02d\t\t    [EMPTY]\n", i);
        }
    }
    printf("--------------------------------\n");
}
int main() {
    int n, key, choice;
    printf("Enter the size of the Hash Table (m, max 100 for 2-digit addresses): ");
    scanf("%d", &m);
    if (m <= 0 || m > MAX_SIZE) {
        printf("Invalid table size. Please enter a value between 1 and %d.\n", MAX_SIZE);
        return 1;
    }
    initializeTable();
    printf("Enter the number of employee records (N): ");
    scanf("%d", &n);
    if (n > m) {
        printf("Warning: Number of records (%d) exceeds table size (%d). Overflow will occur.\n", n, m);
    }
    printf("\nEnter %d unique 4-digit employee keys:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Record %d Key: ", i + 1);
        scanf("%d", &key);

        if (key < 1000 || key > 9999) {
            printf("Invalid input! Please enter a 4-digit integer (1000-9999).\n");
            i--;
            continue;
        }
        insertKey(key);
    }
    displayTable();
    while (1) {
        printf("\n1. Search a Key\n2. Insert a Key\n3. Display Hash Table\n4. Exit\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter 4-digit key to search: ");
                scanf("%d", &key);
                searchKey(key);
                break;
            case 2:
                printf("Enter 4-digit key to insert: ");
                scanf("%d", &key);
                if (key >= 1000 && key <= 9999) {
                    insertKey(key);
                } else {
                    printf("Please enter a valid 4-digit key.\n");
                }
                break;
            case 3:
                displayTable();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}
