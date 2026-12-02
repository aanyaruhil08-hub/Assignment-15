/*Program 5: Read a Text File Line by Line
Write a C program to read story.txt line by line using fgets(). Display each line with its line number and find the longest line in the file.
*/

#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char line[200];
    char longest[200] = "";
    int lineNumber = 0;
    int maxLength = 0;
    int length;

    fp = fopen("story.txt", "r");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        lineNumber++;

        printf("%d: %s", lineNumber, line);

        length = strlen(line);

        if (length > maxLength)
        {
            maxLength = length;
            strcpy(longest, line);
        }
    }

    fclose(fp);

    printf("\nLongest line:\n%s", longest);
    printf("\nLength = %d characters\n", maxLength);

    return 0;
}