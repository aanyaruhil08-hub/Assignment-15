/*Program 3: Copy One Text File to Another
Write a C program to copy the contents of source.txt into destination.txt using fgetc() and fputc(). Display the total number of characters copied.
*/

#include <stdio.h>

int main()
{
    FILE *source, *destination;
    char ch;
    int count = 0;

    source = fopen("source.txt", "r");
    destination = fopen("destination.txt", "w");

    if (source == NULL)
    {
        printf("Source file could not be opened.\n");
        return 1;
    }

    if (destination == NULL)
    {
        printf("Destination file could not be opened.\n");
        fclose(source);
        return 1;
    }

    while ((ch = fgetc(source)) != EOF)
    {
        fputc(ch, destination);
        count++;
    }

    fclose(source);
    fclose(destination);

    printf("File copied successfully.\n");
    printf("Total number of characters copied = %d\n", count);

    return 0;
}