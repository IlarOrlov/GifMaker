#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"
#include "framesOperations.h"
#include "linkedList.h"
#include "projectManager.h"

int main()
{
    Frame* movie = NULL;

    printf("Welcome to Magshimim Movie Maker!\n");
    printf("What would you like to do?\n");
    printf("[0] Create a new project\n");
    printf("[1] Load existing project\n");

    int choice = 0;
    do
    {
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            // Invalid input, clear the input buffer
            while (getchar() != '\n') {}
            printf("Invalid choice. Please enter a valid integer.\n");
            return 0;
        }

        if (choice == 0)
        {
            printf("Working on a new project.\n");
        }
        else if (choice == 1)
        {
            movie = loadProject();
            if (movie == NULL)
            {
                movie = createFrame();
            }
        }
        else
        {
            printf("Invalid choice. Exiting...\n");
            return 0;
        }
    } while (choice != 0 && choice != 1);


    while (1)
    {
        printf("\nWhat would you like to do?\n");
        printf("[0] Exit\n");
        printf("[1] Add new Frame\n");
        printf("[2] Remove a Frame\n");
        printf("[3] Change frame index\n");
        printf("[4] Change frame duration\n");
        printf("[5] Change duration of all frames\n");
        printf("[6] List all frames\n");
        printf("[7] Play the movie once\n");
        printf("[8] Play movie (Press c to stop)\n");
        printf("[9] Save project\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            // Invalid input, clear the input buffer
            while (getchar() != '\n') {}
            printf("Invalid choice. Please enter a valid integer.\n");
            continue;
        }

        switch (choice)
        {
            case 0:
                printf("Exiting...\n");
                return 0;
            case 1:
                addFrame(&movie);
                break;
            case 2:
                removeFrame(&movie);
                break;
            case 3:
                changeFrameIndex(&movie);
                break;
            case 4:
                changeFrameDuration(movie);
                break;
            case 5:
                changeAllFrameDurations(movie);
                break;
            case 6:
                listFrames(movie);
                break;
            case 7:
                playMovieOnce(movie);
                break;
            case 8:
                playMovie(movie);
                break;
            case 9:
                saveProject(movie);
                break;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
        }
    }

    return 0;
}
