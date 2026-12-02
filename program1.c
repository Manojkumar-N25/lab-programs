#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
    int id;
    char title[30];
    char author[30];
    float price;
    char status[10];
};

int count = 0;

void create(struct Book **b, int n)
{
    *b = realloc(*b, (count + n) * sizeof(struct Book));
    for (int i = count; i < count + n; i++)
    {
        printf("\nEnter details of Book %d\n", i + 1);
        printf("Enter Book ID: ");
        scanf("%d", &(*b)[i].id);
        printf("Enter Title: ");
        scanf("%s", (*b)[i].title);
        printf("Enter Author: ");
        scanf("%s", (*b)[i].author);
        printf("Enter Price: ");
        scanf("%f", &(*b)[i].price);
        strcpy((*b)[i].status, "Available");
    }
    count = count + n;
    printf("\n%d books added successfully!\n", n);
}

void display(struct Book *b)
{
    printf("\n===== BOOK RECORDS =====\n");
    for (int i = 0; i < count; i++)
    {
        printf("\nBook %d", i + 1);
        printf("\nID     : %d", b[i].id);
        printf("\nTitle  : %s", b[i].title);
        printf("\nAuthor : %s", b[i].author);
        printf("\nPrice  : %.2f", b[i].price);
        printf("\nStatus : %s\n", b[i].status);
    }
}

void search(struct Book *b)
{
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++)
    {
        if (b[i].id == id)
        {
            printf("\nBook Found!");
            printf("\nID     : %d", b[i].id);
            printf("\nTitle  : %s", b[i].title);
            printf("\nAuthor : %s", b[i].author);
            printf("\nPrice  : %.2f", b[i].price);
            printf("\nStatus : %s\n", b[i].status);
            return;
        }
    }
    printf("\nBook not found!\n");
}

void issueBook(struct Book *b)
{
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++)
    {
        if (b[i].id == id)
        {
            if (strcmp(b[i].status, "Available") == 0)
            {
                strcpy(b[i].status, "Issued");
                printf("\nBook Issued!\n");
            }
            else
            {
                printf("\nBook already issued!\n");
            }
            return;
        }
    }
    printf("\nBook not found!\n");
}

void returnBook(struct Book *b)
{
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++)
    {
        if (b[i].id == id)
        {
            strcpy(b[i].status, "Available");
            printf("\nBook Returned!\n");
            return;
        }
    }
    printf("\nBook not found!\n");
}

int main()
{
    struct Book *b;
    int n, choice;

    printf("Enter number of books to add initially: ");
    scanf("%d", &n);
    b = malloc(n * sizeof(struct Book));
    create(&b, n);

    do
    {
        printf("\n\n========== LIBRARY MENU ==========");
        printf("\n1. Add More Books");
        printf("\n2. Display Books");
        printf("\n3. Search Book");
        printf("\n4. Issue Book");
        printf("\n5. Return Book");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\nHow many books do you want to add? ");
                scanf("%d", &n);
                create(&b, n);
                break;
            case 2: display(b); break;
            case 3: search(b); break;
            case 4: issueBook(b); break;
            case 5: returnBook(b); break;
            case 6: printf("\nExiting program...\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while (choice != 6);

    free(b);
    return 0;
}
