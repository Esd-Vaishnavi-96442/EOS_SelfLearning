#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DB_FILE "movie.dat"

struct movie {
    int id;
    char name[50];
    float rating;
};

/* Function prototypes */
void add_record();
void display_records();
void search_record(int id);
void update_record(int id);
void delete_record(int id);
void count_records();

/* Add record */
void add_record() {
    struct movie m;
    int fd = open(DB_FILE, O_CREAT | O_WRONLY | O_APPEND, 0666);

    printf("Enter ID: ");
    scanf("%d", &m.id);
    printf("Enter Name: ");
    scanf("%s", m.name);
    printf("Enter Rating: ");
    scanf("%f", &m.rating);

    write(fd, &m, sizeof(m));
    close(fd);
}

/* Display all records */
void display_records() {
    struct movie m;
    int fd = open(DB_FILE, O_RDONLY);

    while (read(fd, &m, sizeof(m)) > 0) {
        printf("%d | %s | %.2f\n", m.id, m.name, m.rating);
    }
    close(fd);
}

/* Search by ID */
void search_record(int id) {
    struct movie m;
    int fd = open(DB_FILE, O_RDONLY);
    int found = 0;

    while (read(fd, &m, sizeof(m)) > 0) {
        if (m.id == id) {
            printf("Found: %d | %s | %.2f\n", m.id, m.name, m.rating);
            found = 1;
            break;
        }
    }
    if (!found) printf("Record not found\n");
    close(fd);
}

/* Update record */
void update_record(int id) {
    struct movie m;
    int fd = open(DB_FILE, O_RDWR);

    while (read(fd, &m, sizeof(m)) > 0) {
        if (m.id == id) {
            printf("Enter new name: ");
            scanf("%s", m.name);
            printf("Enter new rating: ");
            scanf("%f", &m.rating);

            lseek(fd, -sizeof(m), SEEK_CUR);
            write(fd, &m, sizeof(m));
            printf("Record updated\n");
            close(fd);
            return;
        }
    }
    printf("Record not found\n");
    close(fd);
}

/* Delete record */
void delete_record(int id) {
    struct movie m;
    int fd = open(DB_FILE, O_RDONLY);
    int temp_fd = open("temp.dat", O_CREAT | O_WRONLY | O_TRUNC, 0666);

    while (read(fd, &m, sizeof(m)) > 0) {
        if (m.id != id) {
            write(temp_fd, &m, sizeof(m));
        }
    }

    close(fd);
    close(temp_fd);

    unlink(DB_FILE);
    rename("temp.dat", DB_FILE);

    printf("Record deleted (if existed)\n");
}

/* Count records */
void count_records() {
    struct movie m;
    int fd = open(DB_FILE, O_RDONLY);
    int count = 0;

    while (read(fd, &m, sizeof(m)) > 0) {
        count++;
    }
    printf("Total records: %d\n", count);
    close(fd);
}

/* Main menu */
int main() {
    int choice, id;

    do {
        printf("\n1. Add\n2. Display\n3. Search\n4. Update\n5. Delete\n6. Count\n0. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add_record(); break;
            case 2: display_records(); break;
            case 3:
                printf("Enter ID: ");
                scanf("%d", &id);
                search_record(id);
                break;
            case 4:
                printf("Enter ID: ");
                scanf("%d", &id);
                update_record(id);
                break;
            case 5:
                printf("Enter ID: ");
                scanf("%d", &id);
                delete_record(id);
                break;
            case 6: count_records(); break;
        }
    } while (choice != 0);

    return 0;
}
