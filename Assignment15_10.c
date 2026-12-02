/*Program 10: Search a Record in a Binary File
Write a C program to search for a student by roll number in students.dat using fread(). Display the complete record if it is found; otherwise display an appropriate message.
*/

#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

int main()
{
    FILE *fp;
    struct Student s;
    int searchRoll;
    int found = 0;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter roll number to search: ");
    scanf("%d", &searchRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.roll == searchRoll)
        {
            printf("\nStudent found!\n");
            printf("Roll Number: %d\n", s.roll);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nStudent record not found.\n");
    }

    fclose(fp);

    return 0;
}