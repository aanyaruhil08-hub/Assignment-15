/*Program 2: Read a Text File Character by Character
Write a C program to open notes.txt and display its contents character by character using fgetc(). Count and display the number of characters, words, and lines.
*/

#include <stdio.h>

int main()
{
    FILE *fp;
    char ch;
    int characters = 0, words = 0, lines = 0;
    int inWord = 0;

    fp = fopen("notes.txt", "r");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
        characters++;

        if (ch == '\n')
            lines++;

        if (ch == ' ' || ch == '\n' || ch == '\t')
        {
            inWord = 0;
        }
        else if (inWord == 0)
        {
            words++;
            inWord = 1;
        }
    }

    fclose(fp);

    printf("\n\nNumber of characters = %d", characters);
    printf("\nNumber of words = %d", words);
    printf("\nNumber of lines = %d\n", lines);

    return 0;
}