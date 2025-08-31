#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gif_lib.h"
#include "projectManager.h"
#include "linkedList.h"
#include "framesOperations.h"

#define LENGTH 200

// Function to save the project to a file
// Gets a pointer to frames' list
// Doesn't return anything
void saveProject(Frame* movie) 
{
    if (movie == NULL)
    {
        printf("The movie is empty. Nothing to save.\n");
        return;
    }

    char filePath[LENGTH] = { "\0" };
    printf("Where to save the project? Enter a full path and file name:\n");

    getchar();
    fgets(filePath, sizeof(filePath), stdin);
    filePath[strcspn(filePath, "\n")] = '\0';  // Remove the trailing newline character

    FILE* file = fopen(filePath, "wb");  // Open the file for writing in binary mode
    if (file == NULL) 
    {
        printf("Error opening file for writing.\n");
        return;
    }

    Frame* current = movie;
    while (current != NULL) 
    {
        fwrite(current, sizeof(Frame), 1, file);
        current = current->next;
    }

    fclose(file);
    printf("File saved successfully.\n");
}


// Function to load a project from a file
// Doesn't get anything
// Returns a pointer to list of loaded frames

Frame* loadProject()
{
    char filePath[LENGTH] = { "\0" };
    printf("Enter the path to the project file:\n");
    getchar();
    fgets(filePath, sizeof(filePath), stdin);
    filePath[strcspn(filePath, "\n")] = '\0';  // Remove the trailing newline character

    FILE* file = fopen(filePath, "rb");  // Open the file for reading in binary mode
    if (file == NULL) 
    {
        printf("Error opening file for reading. Starting a new project\n");
        return NULL;
    }

    Frame* movie = NULL;
    Frame* current = NULL;

    while (1)
    {
        Frame* newFrame = createFrame();
        int bytesRead = fread(newFrame, sizeof(Frame), 1, file);

        if (bytesRead == 0)
        {
            free(newFrame);
            break;  // Reached the end of the file
        }

        newFrame->next = NULL;

        if (movie == NULL)
        {
            movie = newFrame;
            current = newFrame;
        }
        else 
        {
            current->next = newFrame;
            current = current->next;
        }
    }

    fclose(file);
    printf("Project loaded successfully.\n");

    return movie;
}
