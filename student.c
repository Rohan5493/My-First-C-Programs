
#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float m1, m2, m3;
};

void addStudent(struct Student *s, int *n);
void displayStudents(struct Student s[], int n);
void searchStudent(struct Student s[], int n);
void calculate(struct Student *s, int n);
void saveFile(struct Student s[], int n);
void loadFile(struct Student s[], int *n);

int main()
{
    struct Student s[5];
    int n = 0, choice;

    loadFile(s, &n);

    do
    {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Calculate Total and Average\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addStudent(s, &n);
                break;
            case 2:
                displayStudents(s, n);
                break;
            case 3:
                searchStudent(s, n);
                break;
            case 4:
                calculate(s, n);
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 5);

    return 0;
}

void addStudent(struct Student *s, int *n)
{
    if(*n >= 5)
    {
        printf("Maximum 5 students allowed.\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &s[*n].roll);

    printf("Enter name: ");
    scanf(" %[^\n]", s[*n].name);

    printf("Enter marks in 3 subjects: ");
    scanf("%f %f %f", &s[*n].m1, &s[*n].m2, &s[*n].m3);

    (*n)++;

    saveFile(s, *n);
    printf("Student added successfully!\n");
}

void displayStudents(struct Student s[], int n)
{
    int i;

    if(n == 0)
    {
        printf("No records found.\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        printf("\nRoll No: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nMarks: %.2f %.2f %.2f\n",
               s[i].m1, s[i].m2, s[i].m3);
    }
}

void searchStudent(struct Student s[], int n)
{
    int roll, i;

    printf("Enter roll number to search: ");
    scanf("%d", &roll);

    for(i = 0; i < n; i++)
    {
        if(s[i].roll == roll)
        {
            printf("Student found!\n");
            printf("Name: %s\n", s[i].name);
            printf("Marks: %.2f %.2f %.2f\n",
                   s[i].m1, s[i].m2, s[i].m3);
            return;
        }
    }

    printf("Student not found.\n");
}

void calculate(struct Student *s, int n)
{
    int roll, i;
    float total, average;

    printf("Enter roll number: ");
    scanf("%d", &roll);

    for(i = 0; i < n; i++)
    {
        if(s[i].roll == roll)
        {
            total = s[i].m1 + s[i].m2 + s[i].m3;
            average = total / 3;

            printf("Total Marks = %.2f\n", total);
            printf("Average Marks = %.2f\n", average);
            return;
        }
    }

    printf("Student not found.\n");
}

void saveFile(struct Student s[], int n)
{
    FILE *fp;

    fp = fopen("students.dat", "wb");

    if(fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    fwrite(s, sizeof(struct Student), n, fp);
    fclose(fp);
}

void loadFile(struct Student s[], int *n)
{
    FILE *fp;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
        return;

    *n = fread(s, sizeof(struct Student), 5, fp);
    fclose(fp);
}
