/*Program 9: Append Records to a Binary File
Define an Employee structure containing employee ID, name, department, and salary. Write a C program to append new employee records to employees.dat and display all records.
*/

#include <stdio.h>

struct Employee
{
    int id;
    char name[50];
    char department[50];
    float salary;
};

int main()
{
    FILE *fp;
    struct Employee e;
    int n, i;

    fp = fopen("employees.dat", "ab");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter number of employees to add: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of Employee %d:\n", i + 1);

        printf("Employee ID: ");
        scanf("%d", &e.id);

        printf("Name: ");
        scanf(" %[^\n]", e.name);

        printf("Department: ");
        scanf(" %[^\n]", e.department);

        printf("Salary: ");
        scanf("%f", &e.salary);

        fwrite(&e, sizeof(struct Employee), 1, fp);
    }

    fclose(fp);

    fp = fopen("employees.dat", "rb");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("\nAll Employee Records:\n");

    while (fread(&e, sizeof(struct Employee), 1, fp) == 1)
    {
        printf("\nEmployee ID: %d\n", e.id);
        printf("Name: %s\n", e.name);
        printf("Department: %s\n", e.department);
        printf("Salary: %.2f\n", e.salary);
    }

    fclose(fp);

    return 0;
}