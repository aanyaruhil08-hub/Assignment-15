/*Program 4: Append Data to a Text File
Write a C program to append student records to an existing file students.txt. Each record should contain roll number, name, and marks. Display the complete contents after appending.
*/

#include <stdio.h>

int main()
{
    FILE *fp;
    int roll, marks;
    char name[50];

    fp = fopen("students.txt", "a");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    printf("Enter marks: ");
    scanf("%d", &marks);

    fprintf(fp, "%d %s %d\n", roll, name, marks);

    fclose(fp);

    printf("\nRecord appended successfully.\n");

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("\nComplete contents of students.txt:\n");

    int ch;

    while ((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
    }

    fclose(fp);

    return 0;
}