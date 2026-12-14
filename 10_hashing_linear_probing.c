/* Program 10: Hashing with H(K) = K mod m and linear probing */
#include <stdio.h>
#include <stdlib.h>

/* Reads one integer; asks again if the input is not a number */
int readInt(const char *msg)
{
    int x, r;
    printf("%s", msg);
    while ((r = scanf("%d", &x)) != 1) {
        if (r == EOF) exit(0);
        scanf("%*[^\n]");
        printf("Please enter a number: ");
    }
    return x;
}

#define MAX 100                     /* 2-digit addresses: 00 to 99 */

int table[MAX];
int m, count = 0;

void insert(int key)
{
    if (count == m) {
        printf("Hash table full, cannot insert %04d\n", key);
        return;
    }
    int index = key % m;
    if (table[index] != -1)
        printf("Collision for key %04d at address %02d\n", key, index);
    while (table[index] != -1)
        index = (index + 1) % m;    /* linear probing */
    table[index] = key;
    count++;
    printf("Key %04d stored at address %02d\n", key, index);
}

void addKey(int key)
{
    if (key < 0 || key > 9999)
        printf("Skipped %d: key must have at most 4 digits\n", key);
    else
        insert(key);
}

void display(void)
{
    printf("\nAddress   Key\n");
    for (int i = 0; i < m; i++) {
        if (table[i] == -1) printf("  %02d      ----\n", i);
        else                printf("  %02d      %04d\n", i, table[i]);
    }
}

int main(void)
{
    m = readInt("Hash table size m (1-100): ");
    if (m < 1 || m > MAX) {
        printf("Invalid size\n");
        return 0;
    }
    for (int i = 0; i < m; i++) table[i] = -1;

    /* employees.txt: one record per line -> key name */
    FILE *fp = fopen("employees.txt", "r");
    if (fp != NULL) {
        int key;
        char name[50];
        while (fscanf(fp, "%d %49s", &key, name) == 2) {
            printf("\nEmployee: %s\n", name);
            addKey(key);
        }
        fclose(fp);
    } else {
        printf("employees.txt not found, enter keys manually\n");
        int n = readInt("Number of employees: ");
        for (int i = 0; i < n; i++)
            addKey(readInt("4-digit key: "));
    }
    display();
    return 0;
}
