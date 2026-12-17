#include <stdio.h>
#include <stdlib.h>

#define MAX_HT 100
#define EMPTY -1

typedef struct {
    int key;
    char name[32];
} Employee;

Employee hashTable[MAX_HT];

void initTable(int m) {
    for (int i = 0; i < m; i++) {
        hashTable[i].key = EMPTY;
        hashTable[i].name[0] = '\0';
    }
}

void insertRecord(int key, const char *name, int m) {
    int addr = key % m;
    int start = addr;
    int probes = 0;

    while (hashTable[addr].key != EMPTY) {
        if (hashTable[addr].key == key) {
            printf("Duplicate key %04d rejected.\n", key);
            return;
        }
        probes++;
        addr = (addr + 1) % m;
        if (addr == start) {
            printf("Hash Table Overflow! Cannot insert key %04d.\n", key);
            return;
        }
    }

    hashTable[addr].key = key;
    snprintf(hashTable[addr].name, sizeof(hashTable[addr].name), "%s", name);
    if (probes == 0) {
        printf("Key %04d (%s) mapped directly to address %02d.\n", key, name, addr);
    } else {
        printf("Collision for key %04d (H=%02d) resolved via linear probing -> address %02d.\n",
               key, start, addr);
    }
}

void searchRecord(int key, int m) {
    int addr = key % m;
    int start = addr;

    while (hashTable[addr].key != EMPTY) {
        if (hashTable[addr].key == key) {
            printf("Record FOUND at address %02d -> Key: %04d, Name: %s\n",
                   addr, hashTable[addr].key, hashTable[addr].name);
            return;
        }
        addr = (addr + 1) % m;
        if (addr == start) {
            break;
        }
    }
    printf("Record with key %04d NOT FOUND.\n", key);
}

void displayTable(int m) {
    printf("\n Hash Table Contents (SIZE = %d) :\n", m);
    printf("%-10s %-10s %-20s\n", "Address", "Key", "Employee Name");
    printf("----------------------------------------\n");
    for (int i = 0; i < m; i++) {
        if (hashTable[i].key == EMPTY) {
            printf("%02d         %-10s %-20s\n", i, "[EMPTY]", "-");
        } else {
            printf("%02d         %04d       %-20s\n", i, hashTable[i].key, hashTable[i].name);
        }
    }
}

int main(void) {
    int m, n, key, searchKey;
    char name[32];

    printf(" Employee File Hashing (H(K) = K mod m, Linear Probing) :\n");
    printf("Enter Hash Table size m (1 to %d, 2-digit addresses): ", MAX_HT);
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX_HT) {
        printf("Invalid table size.\n");
        return 1;
    }
    initTable(m);

    printf("Enter number of employee records N: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid number of records.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Record %d - Enter 4-digit Key and Name: ", i + 1);
        if (scanf("%d %31s", &key, name) == 2) {
            insertRecord(key, name, m);
        }
    }

    displayTable(m);

    printf("\nEnter a 4-digit Key to search: ");
    if (scanf("%d", &searchKey) == 1) {
        searchRecord(searchKey, m);
    }

    return 0;
}
