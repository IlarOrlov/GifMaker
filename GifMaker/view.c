#include <stdio.h>
#include "view.h"

#define CV_IGNORE_DEBUG_BUILD_GUARD
#include <opencv2/imgcodecs/imgcodecs_c.h>
#include <opencv2\core\core_c.h>
#include <opencv2\highgui\highgui_c.h>

#define ESCAPE_KEY 27
#define C_KEY 99

// Function to play the movie once
// Gets a pointer to frames' list
// Doesn't return anything
void playMovieOnce(Frame* movie) 
{
    if (movie == NULL) 
    {
        printf("The movie is empty!\n");
        return;
    }

    printf("Playing the movie...\n");

    cvNamedWindow("Movie", CV_WINDOW_NORMAL);

    Frame* current = movie;
    while (current != NULL) 
    {
        printf("Frame: %s\n", current->name);

        // Read the frame image using OpenCV
        IplImage* frameImage = cvLoadImage(current->path, CV_LOAD_IMAGE_COLOR);
        if (frameImage == NULL)
        {
            printf("Error loading frame image: %s\n", current->path);
            current = current->next;
            continue;
        }

        // Display the frame image
        cvShowImage("Movie", frameImage);

        // Wait for the specified duration
        int key = cvWaitKey(current->duration);
        if (key == ESCAPE_KEY) // Escape key
        {  
            break;
        }

        current = current->next;
    }

    cvDestroyWindow("Movie");

    printf("End of movie.\n");
}

// Function to play the movie
// Gets a pointer to frames' list
// Doesn't return anything
void playMovie(Frame* movie)
{
    if (movie == NULL) 
    {
        printf("The movie is empty!\n");
        return;
    }

    printf("Playing the movie...\n");

    cvNamedWindow("Movie", CV_WINDOW_NORMAL);

    Frame* current = movie;
    int loop = 1;  // Flag to control the loop
    while (current != NULL && loop) 
    {
        printf("Frame: %s\n", current->name);

        // Read the frame image using OpenCV
        IplImage* frameImage = cvLoadImage(current->path, CV_LOAD_IMAGE_COLOR);
        if (frameImage == NULL) 
        {
            printf("Error loading frame image: %s\n", current->path);
            current = current->next;
            continue;
        }

        // Display the frame image
        cvShowImage("Movie", frameImage);

        // Wait for the specified duration
        int key = cvWaitKey(current->duration);
        if (key == ESCAPE_KEY)   // Escape key
        {
            break;
        }
        else if (key == C_KEY) // 'c' key
        {  
            loop = 0;  // Stop playing the movie
        }

        current = current->next;
        if (current == NULL && loop) 
        {
            current = movie;  // Start the movie again if it's set to loop
        }
    }

    cvDestroyWindow("Movie");

    printf("End of movie.\n");
}