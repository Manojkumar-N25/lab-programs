#include <stdio.h>
#define MAX 100

struct Sparse
{
    int row;
    int col;
    int val;
};

void readSparse(struct Sparse a[], int r, int c, int t)
{
    a[0].row = r;
    a[0].col = c;
    a[0].val = t;
    printf("Enter row col value for %d elements:\n", t);
    for (int i = 1; i <= t; i++)
        scanf("%d %d %d", &a[i].row, &a[i].col, &a[i].val);
}

void displaySparse(struct Sparse a[])
{
    printf("\nRow\tCol\tVal\n");
    for (int i = 0; i <= a[0].val; i++)
        printf("%d\t%d\t%d\n", a[i].row, a[i].col, a[i].val);
}

void addSparse(struct Sparse a[], struct Sparse b[], struct Sparse c[])
{
    if (a[0].row != b[0].row || a[0].col != b[0].col)
    {
        printf("Addition not possible! Dimensions differ.\n");
        c[0].val = 0;
        return;
    }
    c[0].row = a[0].row;
    c[0].col = a[0].col;

    int i = 1, j = 1, k = 1;
    while (i <= a[0].val && j <= b[0].val)
    {
        if (a[i].row == b[j].row && a[i].col == b[j].col)
        {
            c[k].row = a[i].row;
            c[k].col = a[i].col;
            c[k].val = a[i].val + b[j].val;
            i++; j++; k++;
        }
        else if (a[i].row < b[j].row ||
                 (a[i].row == b[j].row && a[i].col < b[j].col))
            c[k++] = a[i++];
        else
            c[k++] = b[j++];
    }
    while (i <= a[0].val) c[k++] = a[i++];
    while (j <= b[0].val) c[k++] = b[j++];
    c[0].val = k - 1;
}

void transposeSparse(struct Sparse a[], struct Sparse b[])
{
    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].val = a[0].val;

    if (a[0].val > 0)
    {
        int k = 1;
        for (int col = 0; col < a[0].col; col++)
            for (int i = 1; i <= a[0].val; i++)
                if (a[i].col == col)
                {
                    b[k].row = a[i].col;
                    b[k].col = a[i].row;
                    b[k].val = a[i].val;
                    k++;
                }
    }
}

int main()
{
    struct Sparse a[MAX], b[MAX], c[MAX], trans[MAX];
    int r1, c1, t1, r2, c2, t2;

    printf("Enter rows, cols, non-zero terms for Matrix A: ");
    scanf("%d %d %d", &r1, &c1, &t1);
    readSparse(a, r1, c1, t1);

    printf("\nEnter rows, cols, non-zero terms for Matrix B: ");
    scanf("%d %d %d", &r2, &c2, &t2);
    readSparse(b, r2, c2, t2);

    printf("\n--- Matrix A ---");
    displaySparse(a);
    printf("\n--- Matrix B ---");
    displaySparse(b);

    addSparse(a, b, c);
    if (c[0].val != 0 || (a[0].row == b[0].row && a[0].col == b[0].col))
    {
        printf("\n--- Addition (A + B) ---");
        displaySparse(c);
    }

    transposeSparse(a, trans);
    printf("\n--- Transpose of Matrix A ---");
    displaySparse(trans);

    transposeSparse(b, trans);
    printf("\n--- Transpose of Matrix B ---");
    displaySparse(trans);

    return 0;
}
