/*Program 12: Demonstrate Random Access Using fseek()
Write a C program to store ten integers in a binary file. Ask the user for a record position and display the integer at that position using fseek(), ftell(), and rewind().
*/

#include <stdio.h>

int main()
{
    FILE *fp;
    int num, position, i;
    long location;

    fp = fopen("numbers.dat", "wb");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter 10 integers:\n");

    for (i = 0; i < 10; i++)
    {
        scanf("%d", &num);
        fwrite(&num, sizeof(int), 1, fp);
    }

    fclose(fp);

    fp = fopen("numbers.dat", "rb");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    printf("Enter record position (1 to 10): ");
    scanf("%d", &position);

    if (position < 1 || position > 10)
    {
        printf("Invalid position.\n");
        fclose(fp);
        return 1;
    }

    fseek(fp, (position - 1) * sizeof(int), SEEK_SET);

    location = ftell(fp);
    printf("File pointer position = %ld bytes\n", location);

    fread(&num, sizeof(int), 1, fp);

    printf("Integer at position %d = %d\n", position, num);

    rewind(fp);

    printf("File pointer after rewind = %ld bytes\n", ftell(fp));

    fclose(fp);

    return 0;
}