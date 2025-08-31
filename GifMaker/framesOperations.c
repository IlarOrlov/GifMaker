#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "framesOperations.h"
#include "projectManager.h"
#include "linkedList.h"
#include "view.h"

#define LENGTH 20

// Function to create a new frame
// Returns a pointer to the frame it has created
// Doesn't get anything
Frame* createFrame()
{
    Frame* newFrame = (Frame*)malloc(sizeof(Frame));
    newFrame->next = NULL;
    return newFrame;
}

// Function to add a new frame to the movie
// Gets a double pointer to frames' list
// Doesn't return anything
void addFrame(Frame** movie)
{
    Frame* newFrame = createFrame();

    printf("*** Creating new frame ***\n");

    printf("Please insert frame path:\n");
    getchar();
    fgets(newFrame->path, sizeof(newFrame->path), stdin);
    newFrame->path[strcspn(newFrame->path, "\n")] = '\0'; // Remove the trailing newline character

    printf("Please insert frame duration (in milliseconds):\n");
    if (scanf("%d", &(newFrame->duration)) != 1)
    {
        // Invalid input, clear the input buffer
        while (getchar() != '\n') {}
        printf("Invalid choice. Please enter a valid integer.\n");
        return;
    }

    // Check if file exists
    FILE* file = fopen(newFrame->path, "r");
    if (file == NULL) 
    {
        printf("Can't find file! Frame will not be added\n");
        free(newFrame);
        return;
    }
    fclose(file);

    while (1)
    {
        printf("Please choose a name for that frame:\n");
        scanf("%s", newFrame->name);

        // Check if the name already exists in the list
        int nameExists = 0;
        Frame* current = *movie;
        while (current != NULL) 
        {
            if (strcmp(current->name, newFrame->name) == 0)
            {
                nameExists = 1;
                break;
            }
            current = current->next;
        }

        if (nameExists) 
        {
            printf("A frame with the name '%s' already exists. Please choose a different name.\n", newFrame->name);
        }
        else 
        {
            break;
        }
    }

    // Add frame to the end of the movie
    if (*movie == NULL) 
    {
        *movie = newFrame;
    }
    else 
    {
        Frame* current = *movie;
        while (current->next != NULL) 
        {
            current = current->next;
        }
        current->next = newFrame;
    }
}

// Function to remove a frame from the movie
// Gets a double pointer to frames' list
// Doesn't return anything
void removeFrame(Frame** movie) 
{
    if (*movie == NULL) 
    {
        printf("The movie is empty!\n");
        return;
    }

    char name[LENGTH] = { "\0" };
    printf("Enter the name of the frame you wish to erase:\n");
    scanf("%s", name);

    if (strcmp((*movie)->name, name) == 0) 
    {
        Frame* temp = *movie;
        *movie = (*movie)->next;
        free(temp);
        printf("Frame '%s' has been removed.\n", name);
        return;
    }

    Frame* current = *movie;
    while (current->next != NULL) 
    {
        if (strcmp(current->next->name, name) == 0) 
        {
            Frame* temp = current->next;
            current->next = temp->next;
            free(temp);
            printf("Frame '%s' has been removed.\n", name);
            return;
        }
        current = current->next;
    }

    printf("Frame '%s' does not exist.\n", name);
}

// Function to change the index of a frame in the movie
// Gets a double pointer to frames' list
// Doesn't return anything
void changeFrameIndex(Frame** head) 
{
    if (*head == NULL)
    {
        printf("The list of frames is empty.\n");
        return;
    }

    char frameName[LENGTH] = { "\0" };
    int newIndex;

    printf("Enter the name of the frame: ");
    scanf("%19s", frameName);

    // Find the frame
    Frame* prevFrame = NULL;
    Frame* currentFrame = *head;
    while (currentFrame != NULL) 
    {
        if (strcmp(currentFrame->name, frameName) == 0) 
        {
            break;
        }
        prevFrame = currentFrame;
        currentFrame = currentFrame->next;
    }

    if (currentFrame == NULL) 
    {
        printf("Frame '%s' does not exist.\n", frameName);
        return;
    }

    printf("Enter the new index in the movie you wish to place the frame: ");
    scanf("%d", &newIndex);

    // Count the number of frames
    int frameCount = 0;
    Frame* temp = *head;
    while (temp != NULL)
    {
        frameCount++;
        temp = temp->next;
    }

    if (newIndex < 1 || newIndex > frameCount) 
    {
        printf("Invalid index. The index must be between 1 and %d.\n", frameCount);
        return;
    }

    // If the frame is already at the desired index, no need to perform any operations
    if (prevFrame == NULL && newIndex == 1) 
    {
        printf("The frame '%s' is already at the desired index.\n", frameName);
        return;
    }

    // Remove the frame from the list
    if (prevFrame == NULL) 
    {
        *head = currentFrame->next;
    }
    else 
    {
        prevFrame->next = currentFrame->next;
    }

    // Insert the frame at the desired index
    temp = *head;
    if (newIndex == 1) 
    {
        currentFrame->next = *head;
        *head = currentFrame;
    }
    else 
    {
        int count = 2;
        while (count < newIndex) 
        {
            temp = temp->next;
            count++;
        }

        currentFrame->next = temp->next;
        temp->next = currentFrame;
    }

    printf("Frame '%s' has been moved to index %d.\n", frameName, newIndex);
}

// Function to change the duration of a frame in the movie
// Gets a pointer to frames' list
// Doesn't return anything
void changeFrameDuration(Frame* movie)
{
    if (movie == NULL) 
    {
        printf("The movie is empty!\n");
        return;
    }

    char name[LENGTH] = { "\0" };
    printf("Enter the name of the frame:\n");
    scanf("%s", name);

    Frame* current = movie;
    while (current != NULL) 
    {
        if (strcmp(current->name, name) == 0) 
        {
            int newDuration;
            printf("Enter the new duration:\n");
            scanf("%d", &newDuration);

            current->duration = newDuration;
            printf("Frame '%s' duration has been changed to %d ms.\n", name, newDuration);
            return;
        }
        current = current->next;
    }

    printf("Frame '%s' does not exist.\n", name);
}

// Function to change the duration of all frames in the movie
// Gets a pointer to frames' list
// Doesn't return anything
void changeAllFrameDurations(Frame* movie)
{
    if (movie == NULL)
    {
        printf("The movie is empty!\n");
        return;
    }

    int newDuration;
    printf("Enter the duration for all frames:\n");
    scanf("%d", &newDuration);

    Frame* current = movie;
    while (current != NULL)
    {
        current->duration = newDuration;
        current = current->next;
    }

    printf("Duration for all frames has been changed to %d ms.\n", newDuration);
}

// Function to list all frames in the movie
// Gets a pointer to frames' list
// Doesn't return anything
void listFrames(Frame* movie)
{
    if (movie == NULL)
    {
        printf("The movie is empty!\n");
        return;
    }

    printf("Name\t\tDuration\tPath\n");
    Frame* current = movie;
    while (current != NULL) 
    {
        printf("%s\t\t%d ms\t\t%s\n", current->name, current->duration, current->path);
        current = current->next;
    }
}

// Function to get the index of the last frame in the movie
// Gets a pointer to frames' list
// Doesn't return anything
int getIndex(Frame* movie)
{
    int count = 0;
    Frame* current = movie;
    while (current != NULL)
    {
        count++;
        current = current->next;
    }
    return count;
}