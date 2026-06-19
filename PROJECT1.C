// Student Management System (SMS project)
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Variable for number of students
int i = 0;

// File to save student data
#define DATA_FILE "students.dat"

// Structure to store the student
struct sinfo {
    char fname[50];
    char lname[50];
    char roll[20];
    char major[50];
    char section[5];  
    float cgpa;
} st[55];

// Save the student data to file
void save_students()
{
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) {
        printf("Warning: Could not save student data!\n");
        return;
    }
    fwrite(&i, sizeof(int), 1, f);
    fwrite(st, sizeof(struct sinfo), i, f);
    fclose(f);
}

// Loads the student data
void load_students()
{
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f)
        return; 
    fread(&i, sizeof(int), 1, f);
    fread(st, sizeof(struct sinfo), i, f);
    fclose(f);
}

void read_line(char *buf, int size)
{
    fgets(buf, size, stdin);
    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

// Function to add the student
void add_student()
{
    printf("\nAdd the Students Details\n");
    printf("-------------------------\n");
    printf("Enter the first name of student: ");
    read_line(st[i].fname, sizeof(st[i].fname));

    printf("Enter the last name of student: ");
    read_line(st[i].lname, sizeof(st[i].lname));

    printf("Enter the Roll Number: ");
    read_line(st[i].roll, sizeof(st[i].roll));

    printf("Enter the Major: ");
    read_line(st[i].major, sizeof(st[i].major));

    printf("Enter the Section (A/B/C/D): ");
    read_line(st[i].section, sizeof(st[i].section));

    printf("Enter the CGPA you obtained: ");
    scanf("%f", &st[i].cgpa);
    getchar();
    i = i + 1;
}

// Function to find the student by the roll number
void find_rl()
{
    char x[20];
    printf("Enter the Roll Number of the student: ");
    read_line(x, sizeof(x));

    int found = 0;
    for (int j = 0; j < i; j++) {
        if (!strcmp(x, st[j].roll)) {
            printf("\n-----The Student's Details-----\n");
            printf("The First name is %s.\n", st[j].fname);
            printf("The Last name is %s.\n", st[j].lname);
            printf("The Major is %s.\n", st[j].major);
            printf("The Section is %s.\n", st[j].section);
            printf("The CGPA is %.2f.\n", st[j].cgpa);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("The Roll Number not Found!\n");
}

// Function to find the student by the first name
void find_fn()
{
    char a[50];
    printf("Enter the First Name of the student: ");
    read_line(a, sizeof(a));

    int found = 0;
    for (int j = 0; j < i; j++) {
        if (!strcmp(st[j].fname, a)) {
            printf("-----The Student's Details-----\n");
            printf("The First name is %s.\n", st[j].fname);
            printf("The Last name is %s.\n", st[j].lname);
            printf("The Roll Number is %s.\n", st[j].roll);
            printf("The Major is %s.\n", st[j].major);
            printf("The Section is %s.\n", st[j].section);
            printf("The CGPA is %.2f.\n", st[j].cgpa);
            found = 1;
        }
    }
    if (!found)
        printf("The First Name not Found!\n");
}

// Function to find the student by the last name
void find_ln()
{
    char a[50];
    printf("Enter the Last Name of the student: ");
    read_line(a, sizeof(a));

    int found = 0;
    for (int j = 0; j < i; j++) {
        if (!strcmp(st[j].lname, a)) {
            printf("-----The Student's Details-----\n");
            printf("The First name is %s.\n", st[j].fname);
            printf("The Last name is %s.\n", st[j].lname);
            printf("The Roll Number is %s.\n", st[j].roll);
            printf("The Major is %s.\n", st[j].major);
            printf("The Section is %s.\n", st[j].section);
            printf("The CGPA is %.2f.\n", st[j].cgpa);
            found = 1;
        }
    }
    if (!found)
        printf("The Last Name not Found!\n");
}

// Function to find the students with major
void find_major()
{
    char m[20];
    printf("Enter the Major: ");
    read_line(m, sizeof(m));

    int found = 0;
    for (int j = 0; j < i; j++) {
        if (!strcmp(st[j].major, m)) {
            printf("\n-----The Student's Details-----\n");
            printf("The First name is %s.\n", st[j].fname);
            printf("The Last name is %s.\n", st[j].lname);
            printf("The Roll Number is %s.\n", st[j].roll);
            printf("The Section is %s.\n", st[j].section);
            printf("The CGPA is %.2f.\n", st[j].cgpa);
            found = 1;
        }
    }
    if (!found)
        printf("No students found in that major!\n");
}

// Function to print the total number of students
void tot_s()
{
    printf("The total number of Student is %d.\n", i);
    printf("\nyou can have a max of 50 students.\n");
    printf("you can have %d more students.\n", 50 - i);
}

// Function to delete a student by roll number
void delete_student()
{
    char x[20];
    printf("Enter the Roll Number of the student to delete: ");
    read_line(x, sizeof(x));

    int found = -1;
    for (int j = 0; j < i; j++) {
        if (!strcmp(x, st[j].roll)) {
            found = j;
            break;
        }
    }

    if (found == -1) {
        printf("The Roll Number not Found!\n");
        return;
    }

    // Shift all students after the deleted one back by one slot
    for (int j = found; j < i - 1; j++) {
        st[j] = st[j + 1];
    }
    i = i - 1;
    printf("Student deleted successfully.\n");
}

// Function to update a student's details by roll number
void update_student()
{
    char x[20];
    printf("Enter the Roll Number of the student to update: ");
    read_line(x, sizeof(x));

    int found = -1;
    for (int j = 0; j < i; j++) {
        if (!strcmp(x, st[j].roll)) {
            found = j;
            break;
        }
    }

    if (found == -1) {
        printf("The Roll Number not Found!\n");
        return;
    }

    printf("\nWhat would you like to update?\n");
    printf("1. First Name\n");
    printf("2. Last Name\n");
    printf("3. Roll Number\n");
    printf("4. Major\n");
    printf("5. Section\n");
    printf("6. CGPA\n");
    printf("Enter your choice: ");
    int c;
    scanf("%d", &c);
    getchar();

    switch (c) {
    case 1:
        printf("Enter new First Name: ");
        read_line(st[found].fname, sizeof(st[found].fname));
        break;
    case 2:
        printf("Enter new Last Name: ");
        read_line(st[found].lname, sizeof(st[found].lname));
        break;
    case 3:
        printf("Enter the new roll number: ");
        read_line(st[found].roll, sizeof(st[found].roll));
        break;
    case 4:
        printf("Enter new Major: ");
        read_line(st[found].major, sizeof(st[found].major));
        break;
    case 5:
        printf("Enter new Section: ");
        read_line(st[found].section, sizeof(st[found].section));
        break;
    case 6:
        printf("Enter new CGPA: ");
        scanf("%f", &st[found].cgpa);
        getchar();
        break;
    default:
        printf("Invalid choice.\n");
        return;
    }

    printf("Student updated successfully.\n");
}

// The Main Funciton
int main()
{
    load_students();
    int choice;
    while (1) {
        printf("\n------HERE ARE SOME TASKS THAT U CAN PERFORM------\n");
        printf("1. Add the Student Details\n");
        printf("2. Find the Student Details by Roll Number\n");
        printf("3. Find the Student Details by First Name\n");
        printf("4. Find the Student Details by Last Name\n");
        printf("5. Find the Students by Major\n");
        printf("6. Find the Total number of Students\n");
        printf("7. Delete a Student\n");
        printf("8. Update a Student\n");
        printf("9. To Exit\n");
        printf("Enter what you'd like to do: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
        case 1:
            add_student();
            save_students();
            break;
        case 2:
            find_rl();
            break;
        case 3:
            find_fn();
            break;
        case 4:
            find_ln();
            break;
        case 5:
            find_major();
            break;
        case 6:
            tot_s();
            break;
        case 7:
            delete_student();
            save_students();
            break;
        case 8:
            update_student();
            save_students();
            break;
        case 9:
            save_students();
            exit(0);
            break;
        }
    }
}
