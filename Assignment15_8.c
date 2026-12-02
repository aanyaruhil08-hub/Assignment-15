/*Program 8: Store and Retrieve Student Records in a Binary File
Define a structure Student containing roll number, name, and marks. Store five student records in students.dat using fwrite(), read them using fread(), and display all records.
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
    struct Student s[5];
    int i;

    fp = fopen("students.dat", "wb");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter details of 5 students:\n");

    for (i = 0; i < 5; i++)
    {
        printf("\nStudent %d\n", i + 1);

        printf("Roll number: ");
        scanf("%d", &s[i].roll);

        printf("Name: ");
        scanf(" %[^\n]", s[i].name);

        printf("Marks: ");
        scanf("%f", &s[i].marks);

        fwrite(&s[i], sizeof(struct Student), 1, fp);
    }

    fclose(fp);

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("\nStudent Records:\n");

    for (i = 0; i < 5; i++)
    {
        fread(&s[i], sizeof(struct Student), 1, fp);

        printf("\nStudent %d\n", i + 1);
        printf("Roll Number: %d\n", s[i].roll);
        printf("Name: %s\n", s[i].name);
        printf("Marks: %.2f\n", s[i].marks);
    }

    fclose(fp);

    return 0;
}