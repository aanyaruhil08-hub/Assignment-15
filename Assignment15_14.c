/*Program 14: Clean and Preprocess a Dataset
Write a C program to preprocess students.csv. Remove blank lines, detect duplicate student IDs, detect marks or attendance outside 0–100, replace missing marks with the average marks, write the cleaned data into cleaned_students.csv, and generate a report containing the original, duplicate, invalid, corrected, and final record counts.
*/

#include <stdio.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
    int missingMarks;
};

int main()
{
    FILE *fp, *clean, *report;

    struct Student s[100], temp;

    char line[200];
    char marks[20];

    int count = 0;
    int original = 0;
    int duplicate = 0;
    int invalid = 0;
    int corrected = 0;

    int i, j;
    int isDuplicate;

    float sum = 0;
    float average = 0;
    int validMarks = 0;

    fp = fopen("students.csv", "r");

    if (fp == NULL)
    {
        printf("Cannot open students.csv\n");
        return 1;
    }

    /* Skip header */
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        /* Skip blank lines */
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        original++;

        temp.missingMarks = 0;

        /*
           First try reading a normal record
           Example:
           101,Asha,18,Female,85,90
        */

        if (sscanf(line, "%d,%49[^,],%d,%19[^,],%19[^,],%f",
                   &temp.id,
                   temp.name,
                   &temp.age,
                   temp.gender,
                   marks,
                   &temp.attendance) == 6)
        {
            sscanf(marks, "%f", &temp.marks);
        }

        /*
           Check for missing marks
           Example:
           102,Rahul,19,Male,,88
        */

        else if (sscanf(line, "%d,%49[^,],%d,%19[^,],,%f",
                        &temp.id,
                        temp.name,
                        &temp.age,
                        temp.gender,
                        &temp.attendance) == 5)
        {
            temp.missingMarks = 1;
            temp.marks = 0;
        }

        else
        {
            invalid++;
            continue;
        }

        /* Check invalid marks and attendance */

        if ((!temp.missingMarks &&
             (temp.marks < 0 || temp.marks > 100)) ||
            temp.attendance < 0 ||
            temp.attendance > 100)
        {
            invalid++;
            continue;
        }

        /* Check duplicate ID */

        isDuplicate = 0;

        for (j = 0; j < count; j++)
        {
            if (s[j].id == temp.id)
            {
                isDuplicate = 1;
                break;
            }
        }

        if (isDuplicate)
        {
            duplicate++;
            continue;
        }

        /* Store valid record */

        s[count] = temp;

        if (temp.missingMarks == 0)
        {
            sum = sum + temp.marks;
            validMarks++;
        }

        count++;
    }

    fclose(fp);

    /* Calculate average marks */

    if (validMarks > 0)
        average = sum / validMarks;

    /* Replace missing marks */

    for (i = 0; i < count; i++)
    {
        if (s[i].missingMarks == 1)
        {
            s[i].marks = average;
            corrected++;
        }
    }

    /* Write cleaned data */

    clean = fopen("cleaned_students.csv", "w");

    if (clean == NULL)
    {
        printf("Cannot create cleaned_students.csv\n");
        return 1;
    }

    fprintf(clean, "ID,Name,Age,Gender,Marks,Attendance\n");

    for (i = 0; i < count; i++)
    {
        fprintf(clean, "%d,%s,%d,%s,%.2f,%.2f\n",
                s[i].id,
                s[i].name,
                s[i].age,
                s[i].gender,
                s[i].marks,
                s[i].attendance);
    }

    fclose(clean);

    /* Generate report */

    report = fopen("report.txt", "w");

    if (report == NULL)
    {
        printf("Cannot create report.txt\n");
        return 1;
    }

    fprintf(report, "DATA CLEANING REPORT\n");
    fprintf(report, "Original records  = %d\n", original);
    fprintf(report, "Duplicate records = %d\n", duplicate);
    fprintf(report, "Invalid records   = %d\n", invalid);
    fprintf(report, "Corrected records = %d\n", corrected);
    fprintf(report, "Final records     = %d\n", count);

    fclose(report);

    printf("\nDataset cleaned successfully.\n");
    printf("Average marks = %.2f\n", average);

    printf("\nOriginal records  = %d\n", original);
    printf("Duplicate records = %d\n", duplicate);
    printf("Invalid records   = %d\n", invalid);
    printf("Corrected records = %d\n", corrected);
    printf("Final records     = %d\n", count);

    return 0;
}