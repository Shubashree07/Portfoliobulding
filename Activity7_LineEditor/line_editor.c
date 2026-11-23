
#include <stdio.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

char lines[MAX_LINES][MAX_LENGTH];
int lineCount = 0;

// Insert a new line
void insertLine()
{
    int position;

    if (lineCount >= MAX_LINES)
    {
        printf("Document is full!\n");
        return;
    }

    printf("Enter position to insert (1 to %d): ", lineCount + 1);

    if (scanf("%d", &position) != 1)
    {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }

    getchar();

    if (position < 1 || position > lineCount + 1)
    {
        printf("Invalid position!\n");
        return;
    }

    for (int i = lineCount; i >= position; i--)
    {
        strcpy(lines[i], lines[i - 1]);
    }

    printf("Enter the line: ");
    fgets(lines[position - 1], MAX_LENGTH, stdin);

    lines[position - 1][strcspn(lines[position - 1], "\n")] = '\0';

    lineCount++;

    printf("Line inserted successfully!\n");
}

// Delete a line
void deleteLine()
{
    int position;

    if (lineCount == 0)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("Enter line number to delete: ");

    if (scanf("%d", &position) != 1)
    {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }

    if (position < 1 || position > lineCount)
    {
        printf("Invalid position!\n");
        return;
    }

    for (int i = position - 1; i < lineCount - 1; i++)
    {
        strcpy(lines[i], lines[i + 1]);
    }

    lineCount--;

    printf("Line deleted successfully!\n");
}

// Display document
void displayDocument()
{
    if (lineCount == 0)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("\n----- DOCUMENT -----\n");

    for (int i = 0; i < lineCount; i++)
    {
        printf("%d: %s\n", i + 1, lines[i]);
    }

    printf("--------------------\n");
}

// Save document to file
void saveFile()
{
    FILE *fp = fopen("document.txt", "w");

    if (fp == NULL)
    {
        printf("Error saving file!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++)
    {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);

    printf("Document saved successfully to document.txt!\n");
}

// Load document from file
void loadFile()
{
    FILE *fp = fopen("document.txt", "r");

    if (fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    lineCount = 0;

    while (lineCount < MAX_LINES &&
           fgets(lines[lineCount], MAX_LENGTH, fp) != NULL)
    {
        lines[lineCount][strcspn(lines[lineCount], "\n")] = '\0';
        lineCount++;
    }

    fclose(fp);

    printf("Document loaded successfully!\n");
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== SIMPLE LINE EDITOR =====\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save Document\n");
        printf("5. Load Document\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                insertLine();
                break;

            case 2:
                deleteLine();
                break;

            case 3:
                displayDocument();
                break;

            case 4:
                saveFile();
                break;

            case 5:
                loadFile();
                break;

            case 6:
                printf("Exiting Line Editor. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
