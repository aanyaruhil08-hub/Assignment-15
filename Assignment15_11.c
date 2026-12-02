/*Program 11: Update a Record in a Binary File
Write a C program to update the marks of a student in students.dat. Locate the record by roll number, modify the marks, and rewrite it using fseek() and fwrite().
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
    float newMarks;
    int found = 0;

    fp = fopen("students.dat", "rb+");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter roll number to update: ");
    scanf("%d", &searchRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.roll == searchRoll)
        {
            printf("Current marks: %.2f\n", s.marks);

            printf("Enter new marks: ");
            scanf("%f", &newMarks);

            s.marks = newMarks;

            fseek(fp, -sizeof(struct Student), SEEK_CUR);

            fwrite(&s, sizeof(struct Student), 1, fp);

            found = 1;
            break;
        }
    }

    if (found == 1)
        printf("Student record updated successfully.\n");
    else
        printf("Student record not found.\n");

    fclose(fp);

    return 0;
}