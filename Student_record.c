#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_SUBJECTS 5
#define FILE_NAME "students.txt"

// Structure for Date of Birth
struct Date {
    int day;
    int month;
    int year;
};

// Structure for Student
struct Student {
    int rollNo;
    char name[50];
    struct Date dob;
    int marks[MAX_SUBJECTS];
};

// Function declarations
int readInteger(const char *message);
void readName(char name[]);
int findStudent(struct Student *students, int count, int rollNo);
void addStudent(struct Student *students, int *count);
void displayStudent(struct Student *student);
void displayAll(struct Student *students, int count);
void searchStudent(struct Student *students, int count);
void updateStudent(struct Student *students, int count);
float calculateGPA(struct Student *student);
void saveRecords(struct Student *students, int count);
void loadRecords(struct Student *students, int *count);

// Read an integer safely
int readInteger(const char *message) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error. Please try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtol(input, &end, 10);

        if (end == input || (*end != '\n' && *end != '\0')) {
            printf("Invalid input. Enter a number.\n");
            continue;
        }

        if (value < -2147483647L - 1 ||
            value > 2147483647L) {
            printf("Number is out of range.\n");
            continue;
        }

        return (int)value;
    }
}

// Read student name
void readName(char name[]) {
    while (1) {
        printf("Enter Student Name: ");

        if (fgets(name, 50, stdin) == NULL) {
            clearerr(stdin);
            continue;
        }

        name[strcspn(name, "\n")] = '\0';

        if (strlen(name) > 0) {
            break;
        }

        printf("Name cannot be empty.\n");
    }
}

// Find student using roll number
int findStudent(struct Student *students, int count,
                int rollNo) {

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == rollNo) {
            return i;
        }
    }

    return -1;
}

// Add a new student
void addStudent(struct Student *students, int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Student limit reached!\n");
        return;
    }

    struct Student *s = &students[*count];

    printf("\n--- ADD STUDENT ---\n");

    while (1) {
        s->rollNo = readInteger("Enter Roll Number: ");

        if (s->rollNo <= 0) {
            printf("Roll number must be positive.\n");
        }
        else if (findStudent(students, *count,
                             s->rollNo) != -1) {
            printf("Roll number already exists!\n");
        }
        else {
            break;
        }
    }

    readName(s->name);

    printf("\nEnter Date of Birth:\n");

    while (1) {
        s->dob.day = readInteger("Day: ");
        s->dob.month = readInteger("Month: ");
        s->dob.year = readInteger("Year: ");

        if (s->dob.day >= 1 && s->dob.day <= 31 &&
            s->dob.month >= 1 && s->dob.month <= 12 &&
            s->dob.year >= 1900 && s->dob.year <= 2100) {
            break;
        }

        printf("Invalid date. Enter again.\n");
    }

    printf("\nEnter Marks (0 to 100):\n");

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        char message[50];

        sprintf(message, "Subject %d: ", i + 1);

        while (1) {
            s->marks[i] = readInteger(message);

            if (s->marks[i] >= 0 &&
                s->marks[i] <= 100) {
                break;
            }

            printf("Marks must be between 0 and 100.\n");
        }
    }

    (*count)++;

    printf("\nStudent added successfully!\n");
}

// Calculate GPA
float calculateGPA(struct Student *student) {
    int total = 0;

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        total += student->marks[i];
    }

    // Assumption: GPA is average marks divided by 10
    return (float)total / (MAX_SUBJECTS * 10.0f);
}

// Display one student
void displayStudent(struct Student *student) {
    printf("\n----------------------------\n");

    printf("Roll Number: %d\n", student->rollNo);
    printf("Name: %s\n", student->name);

    printf("Date of Birth: %02d-%02d-%04d\n",
           student->dob.day,
           student->dob.month,
           student->dob.year);

    printf("Subject Marks:\n");

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        printf("Subject %d: %d\n",
               i + 1, student->marks[i]);
    }

    printf("GPA: %.2f / 10.00\n",
           calculateGPA(student));

    printf("----------------------------\n");
}

// Display all students
void displayAll(struct Student *students, int count) {
    if (count == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\n===== ALL STUDENT RECORDS =====\n");

    for (int i = 0; i < count; i++) {
        displayStudent(&students[i]);
    }
}

// Search student
void searchStudent(struct Student *students, int count) {
    int rollNo;
    int index;

    printf("\n--- SEARCH STUDENT ---\n");

    rollNo = readInteger("Enter Roll Number: ");

    index = findStudent(students, count, rollNo);

    if (index == -1) {
        printf("Student not found!\n");
    }
    else {
        printf("\nStudent found!\n");
        displayStudent(&students[index]);
    }
}

// Update student details
void updateStudent(struct Student *students, int count) {
    int rollNo;
    int index;
    int choice;

    printf("\n--- UPDATE STUDENT ---\n");

    rollNo = readInteger("Enter Roll Number: ");

    index = findStudent(students, count, rollNo);

    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    struct Student *s = &students[index];

    printf("\n1. Update Name\n");
    printf("2. Update Date of Birth\n");
    printf("3. Update Subject Marks\n");

    choice = readInteger("Enter your choice: ");

    switch (choice) {

        case 1:
            readName(s->name);
            printf("Name updated successfully!\n");
            break;

        case 2:
            while (1) {
                s->dob.day = readInteger("Enter Day: ");
                s->dob.month = readInteger("Enter Month: ");
                s->dob.year = readInteger("Enter Year: ");

                if (s->dob.day >= 1 && s->dob.day <= 31 &&
                    s->dob.month >= 1 && s->dob.month <= 12 &&
                    s->dob.year >= 1900 && s->dob.year <= 2100) {
                    break;
                }

                printf("Invalid date. Try again.\n");
            }

            printf("Date updated successfully!\n");
            break;

        case 3:
            for (int i = 0; i < MAX_SUBJECTS; i++) {
                char message[50];

                sprintf(message, "Enter Subject %d Marks: ",
                        i + 1);

                while (1) {
                    s->marks[i] = readInteger(message);

                    if (s->marks[i] >= 0 &&
                        s->marks[i] <= 100) {
                        break;
                    }

                    printf("Enter marks between 0 and 100.\n");
                }
            }

            printf("Marks updated successfully!\n");
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    saveRecords(students, count);
}

// Save records to file
void saveRecords(struct Student *students, int count) {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Error opening file for saving!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        struct Student *s = &students[i];

        fprintf(fp, "%d\n", s->rollNo);
        fprintf(fp, "%s\n", s->name);

        fprintf(fp, "%d %d %d\n",
                s->dob.day,
                s->dob.month,
                s->dob.year);

        for (int j = 0; j < MAX_SUBJECTS; j++) {
            fprintf(fp, "%d ", s->marks[j]);
        }

        fprintf(fp, "\n");
    }

    if (fclose(fp) != 0) {
        printf("Error closing file after saving!\n");
        return;
    }

    printf("Student records saved successfully!\n");
}

// Load records from file
void loadRecords(struct Student *students, int *count) {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("No previous records found. Starting fresh.\n");
        return;
    }

    *count = 0;

    while (*count < MAX_STUDENTS) {
        struct Student temp;

        int result = fscanf(fp,
            "%d\n%49[^\n]\n%d %d %d\n%d %d %d %d %d",
            &temp.rollNo,
            temp.name,
            &temp.dob.day,
            &temp.dob.month,
            &temp.dob.year,
            &temp.marks[0],
            &temp.marks[1],
            &temp.marks[2],
            &temp.marks[3],
            &temp.marks[4]);

        if (result == EOF) {
            break;
        }

        if (result != 10) {
            printf("Warning: Invalid record found in file.\n");
            break;
        }

        students[*count] = temp;
        (*count)++;
    }

    if (ferror(fp)) {
        printf("Error reading student file!\n");
    }

    fclose(fp);

    printf("%d student record(s) loaded successfully.\n",
           *count);
}

// Main function
int main() {
    struct Student students[MAX_STUDENTS];

    int count = 0;
    int choice;

    loadRecords(students, &count);

    do {
        printf("\n================================\n");
        printf("       STUDENT RECORD SYSTEM\n");
        printf("================================\n");

        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Calculate GPA\n");
        printf("6. Save Records\n");
        printf("7. Load Records\n");
        printf("8. Exit\n");

        printf("================================\n");

        choice = readInteger("Enter your choice: ");

        switch (choice) {

            case 1:
                addStudent(students, &count);
                saveRecords(students, count);
                break;

            case 2:
                displayAll(students, count);
                break;

            case 3:
                searchStudent(students, count);
                break;

            case 4:
                updateStudent(students, count);
                break;

            case 5: {
                int rollNo;
                int index;

                rollNo = readInteger("Enter Roll Number: ");

                index = findStudent(students, count, rollNo);

                if (index == -1) {
                    printf("Student not found!\n");
                }
                else {
                    printf("GPA of %s is %.2f / 10.00\n",
                           students[index].name,
                           calculateGPA(&students[index]));
                }

                break;
            }

            case 6:
                saveRecords(students, count);
                break;

            case 7:
                loadRecords(students, &count);
                break;

            case 8:
                saveRecords(students, count);
                printf("Thank you for using Student Record System!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}
