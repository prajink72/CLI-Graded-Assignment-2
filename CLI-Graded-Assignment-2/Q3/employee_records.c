#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#define FILE_NAME "employees.dat"

typedef struct {
    int id;
    char name[20];
    float salary;
} Employee;

int main() {
    int fd = open(FILE_NAME, O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        printf("File could not be opened\n");
        return 1;
    }

    // Write initial employee records
    Employee e1 = {101, "Alia",  45000.0};
    Employee e2 = {102, "Karan", 52000.0};
    Employee e3 = {103, "Rishi", 48000.0};

    write(fd, &e1, sizeof(Employee));
    write(fd, &e2, sizeof(Employee));
    write(fd, &e3, sizeof(Employee));
    printf("3 employee records written\n");

    // Update record 2 (Karan's salary) without touching the other records
    Employee updated = {102, "Karan", 60000.0};
    lseek(fd, 1 * sizeof(Employee), SEEK_SET);
    write(fd, &updated, sizeof(Employee));
    printf("Record 2 updated\n\n");

    // Move back to start and read all records back
    lseek(fd, 0, SEEK_SET);
    Employee emp;

    printf("Employee Records\n");
    printf("------------------------\n");
    while (read(fd, &emp, sizeof(Employee)) > 0) {
        printf("ID: %d\tName: %s\tSalary: %.2f\n", emp.id, emp.name, emp.salary);
    }

    close(fd);
    return 0;
}
