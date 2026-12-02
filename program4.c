#include <stdio.h>
#define MAX 3

int queue[MAX];
int front = -1, rear = -1;

void addJob()
{
    int job;
    if (rear == MAX - 1)
    {
        printf("Queue Overflow!\n");
        return;
    }
    printf("Enter print job number: ");
    scanf("%d", &job);
    if (front == -1)
        front = 0;
    rear++;
    queue[rear] = job;
    printf("Print job added successfully.\n");
}

void processJob()
{
    if (front == -1 || front > rear)
    {
        printf("Queue Underflow! No jobs to process.\n");
        return;
    }
    printf("Processing print job: %d\n", queue[front]);
    front++;
    if (front > rear)
        front = rear = -1;
}

void countJobs()
{
    if (front == -1)
        printf("Number of waiting jobs: 0\n");
    else
        printf("Number of waiting jobs: %d\n", rear - front + 1);
}

void displayJobs()
{
    int i;
    if (front == -1)
    {
        printf("Printer Queue is empty.\n");
        return;
    }
    printf("Waiting print jobs: ");
    for (i = front; i <= rear; i++)
        printf("%d ", queue[i]);
    printf("\n");
}

int main()
{
    int choice;
    while (1)
    {
        printf("\n--- Printer Queue Menu ---\n");
        printf("1. Add Print Job\n");
        printf("2. Process Print Job\n");
        printf("3. Count Waiting Jobs\n");
        printf("4. Display Queue\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: addJob(); break;
        case 2: processJob(); break;
        case 3: countJobs(); break;
        case 4: displayJobs(); break;
        case 5: return 0;
        default: printf("Invalid choice!\n");
        }
    }
}
