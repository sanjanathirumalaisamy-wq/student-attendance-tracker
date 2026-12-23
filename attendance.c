/* Student Attendance Tracker using Structures and Files */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100                    /* maximum number of students */
#define FILE_NAME "attendance.dat" /* binary file that stores the records */
#define MIN_PERCENT 75.0f          /* minimum attendance required */

struct Student {
    int roll;
    char name[50];
    int present; /* classes attended */
    int total;   /* classes held */
};

struct Student list[MAX];
int count = 0;

/* Read one line of text; stop the program if input has ended */
void readLine(char text[], int size)
{
    int c;
    if (fgets(text, size, stdin) == NULL)
        exit(0);
    if (strchr(text, '\n') == NULL)
        while ((c = getchar()) != '\n' && c != EOF)
            ; /* discard the extra characters */
    text[strcspn(text, "\n")] = '\0';
}

/* Ask until the user enters a positive whole number */
int readNumber(const char *message)
{
    char line[20], extra;
    int n;
    while (1) {
        printf("%s", message);
        readLine(line, sizeof line);
        if (sscanf(line, "%d %c", &n, &extra) == 1 && n > 0)
            return n;
        printf("Please enter a positive number.\n");
    }
}

/* Load saved records when the program starts */
void loadData(void)
{
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return; /* first run: no file yet */
    count = (int)fread(list, sizeof(struct Student), MAX, fp);
    fclose(fp);
}

/* Write all records to the file */
void saveData(void)
{
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Error: could not save the data.\n");
        return;
    }
    if (fwrite(list, sizeof(struct Student), count, fp) != (size_t)count)
        printf("Error: could not save the data.\n");
    fclose(fp);
}

/* Return the position of a roll number, or -1 if not found */
int findStudent(int roll)
{
    int i;
    for (i = 0; i < count; i++)
        if (list[i].roll == roll)
            return i;
    return -1;
}

float percentage(struct Student s)
{
    if (s.total == 0)
        return 0.0f; /* avoid division by zero */
    return 100.0f * s.present / s.total;
}

void printHeader(void)
{
    printf("\n%-6s %-20s %-8s %-6s %s\n", "Roll", "Name", "Present", "Total", "Percent");
    printf("--------------------------------------------------\n");
}

void printStudent(struct Student s)
{
    printf("%-6d %-20.20s %-8d %-6d %.2f\n",
           s.roll, s.name, s.present, s.total, percentage(s));
}

void addStudent(void)
{
    struct Student s;
    if (count == MAX) {
        printf("The list is full.\n");
        return;
    }
    s.roll = readNumber("Roll number: ");
    if (findStudent(s.roll) != -1) {
        printf("This roll number already exists.\n");
        return;
    }
    memset(s.name, 0, sizeof s.name);
    printf("Name: ");
    readLine(s.name, sizeof s.name);
    if (s.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    s.present = 0;
    s.total = 0;
    list[count++] = s;
    saveData();
    printf("Student added.\n");
}

/* Mark one class for every student */
void markAttendance(void)
{
    int i;
    char answer[10];
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        do {
            printf("%d %s - present? (p/a): ", list[i].roll, list[i].name);
            readLine(answer, sizeof answer);
        } while (strcmp(answer, "p") != 0 && strcmp(answer, "P") != 0 &&
                 strcmp(answer, "a") != 0 && strcmp(answer, "A") != 0);
        if (answer[0] == 'p' || answer[0] == 'P')
            list[i].present++;
        list[i].total++;
    }
    saveData();
    printf("Attendance saved.\n");
}

void viewAll(void)
{
    int i;
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }
    printHeader();
    for (i = 0; i < count; i++)
        printStudent(list[i]);
}

void searchStudent(void)
{
    int i = findStudent(readNumber("Roll number to search: "));
    if (i == -1) {
        printf("Student not found.\n");
        return;
    }
    printHeader();
    printStudent(list[i]);
}

/* List students below the minimum percentage */
void showShortage(void)
{
    int i, found = 0;
    printf("\nStudents below %.0f%%:", MIN_PERCENT);
    printHeader();
    for (i = 0; i < count; i++) {
        if (list[i].total > 0 && percentage(list[i]) < MIN_PERCENT) {
            printStudent(list[i]);
            found = 1;
        }
    }
    if (!found)
        printf("None.\n");
}

void deleteStudent(void)
{
    int i = findStudent(readNumber("Roll number to delete: "));
    if (i == -1) {
        printf("Student not found.\n");
        return;
    }
    for (; i < count - 1; i++)
        list[i] = list[i + 1]; /* shift the later records up */
    count--;
    saveData();
    printf("Student deleted.\n");
}

int main(void)
{
    int choice;
    loadData();
    do {
        printf("\n===== STUDENT ATTENDANCE TRACKER =====\n");
        printf("1. Add student\n2. Mark attendance\n3. View all\n");
        printf("4. Search student\n5. Shortage list\n6. Delete student\n7. Exit\n");
        choice = readNumber("Enter your choice: ");
        switch (choice) {
        case 1: addStudent(); break;
        case 2: markAttendance(); break;
        case 3: viewAll(); break;
        case 4: searchStudent(); break;
        case 5: showShortage(); break;
        case 6: deleteStudent(); break;
        case 7: printf("Goodbye!\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 7);
    return 0;
}
