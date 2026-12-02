#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student
{
    char usn[20];
    char name[50];
    int sem;
    char dept[20];
    struct student *next;
};

typedef struct student NODE;
NODE *first = NULL;

NODE *getnode()
{
    NODE *new = (NODE *)malloc(sizeof(NODE));
    if (new == NULL)
    {
        printf("Memory allocation failed\n");
        exit(0);
    }
    printf("Enter USN: ");
    scanf("%s", new->usn);
    printf("Enter Name: ");
    scanf(" %[^\n]", new->name);
    printf("Enter Semester (1-8): ");
    scanf("%d", &new->sem);
    printf("Enter Department: ");
    scanf(" %[^\n]", new->dept);
    new->next = NULL;
    return new;
}

void insert_end()
{
    NODE *new = getnode();
    NODE *temp;
    if (first == NULL)
    {
        first = new;
        return;
    }
    temp = first;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = new;
}

void create()
{
    int n, i;
    printf("Enter number of students: ");
    scanf("%d", &n);
    for (i = 1; i <= n; i++)
    {
        printf("\nEnter details of student %d:\n", i);
        insert_end();
    }
}

void display()
{
    NODE *temp = first;
    if (first == NULL)
    {
        printf("List is empty\n");
        return;
    }
    printf("\nUSN\tName\tSemester\tDepartment\n");
    while (temp != NULL)
    {
        printf("%s\t%s\t%d\t\t%s\n", temp->usn, temp->name, temp->sem, temp->dept);
        temp = temp->next;
    }
}

void display_sem()
{
    NODE *temp = first;
    int sem, found = 0;
    printf("Enter semester: ");
    scanf("%d", &sem);
    while (temp != NULL)
    {
        if (temp->sem == sem)
        {
            printf("%s\t%s\t%d\t%s\n", temp->usn, temp->name, temp->sem, temp->dept);
            found = 1;
        }
        temp = temp->next;
    }
    if (found == 0)
        printf("No students found in this semester\n");
}

void insert_after()
{
    NODE *temp = first;
    NODE *new;
    char key[50];
    printf("Enter the name after which to insert: ");
    scanf(" %[^\n]", key);
    while (temp != NULL && strcmp(temp->name, key) != 0)
        temp = temp->next;
    if (temp == NULL)
    {
        printf("Student not found\n");
        return;
    }
    printf("Enter new student details:\n");
    new = getnode();
    new->next = temp->next;
    temp->next = new;
    printf("Student inserted successfully\n");
}

void delete_student()
{
    NODE *temp = first;
    NODE *prev = NULL;
    char key[20];
    printf("Enter USN to delete: ");
    scanf("%s", key);
    while (temp != NULL && strcmp(temp->usn, key) != 0)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("Student not found\n");
        return;
    }
    if (prev == NULL)
        first = temp->next;
    else
        prev->next = temp->next;
    free(temp);
    printf("Student deleted successfully\n");
}

int main()
{
    int choice;
    while (1)
    {
        printf("\n----- STUDENT RECORD MANAGEMENT -----\n");
        printf("1. Create Student Records\n");
        printf("2. View All Student Records\n");
        printf("3. Display Students by Semester\n");
        printf("4. Insert After Given Student Name\n");
        printf("5. Delete Student by USN\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: create(); break;
        case 2: display(); break;
        case 3: display_sem(); break;
        case 4: insert_after(); break;
        case 5: delete_student(); break;
        case 6: exit(0);
        default: printf("Invalid choice\n");
        }
    }
    return 0;
}
