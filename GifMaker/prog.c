#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CV_IGNORE_DEBUG_BUILD_GUARD
#include <opencv2/imgcodecs/imgcodecs_c.h>
#include <opencv2\core\core_c.h>
#include <opencv2\highgui\highgui_c.h>


// Structure to represent a frame
typedef struct Frame {
    char name[20];
    int duration;
    char path[100];
    struct Frame* next;
} Frame;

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
void addFrame(Frame** movie) 
{
    Frame* newFrame = createFrame();

    printf("*** Creating new frame ***\n");

    printf("Please insert frame path:\n");
    getchar();
    fgets(newFrame->path, sizeof(newFrame->path), stdin);
    newFrame->path[strcspn(newFrame->path, "\n")] = '\0'; // Remove the trailing newline character

    printf("Please insert frame duration (in milliseconds):\n");
    scanf("%d", &(newFrame->duration));

    // Check if file exists
    FILE* file = fopen(newFrame->path, "r");
    if (file == NULL) {
        printf("Can't find file! Frame will not be added\n");
        free(newFrame);
        return;
    }
    fclose(file);

    while (1) {
        printf("Please choose a name for that frame:\n");
        scanf("%s", newFrame->name);

        // Check if the name already exists in the list
        int nameExists = 0;
        Frame* current = *movie;
        while (current != NULL) {
            if (strcmp(current->name, newFrame->name) == 0) {
                nameExists = 1;
                break;
            }
            current = current->next;
        }

        if (nameExists) {
            printf("A frame with the name '%s' already exists. Please choose a different name.\n", newFrame->name);
        }
        else {
            break;
        }
    }

    // Add frame to the end of the movie
    if (*movie == NULL) {
        *movie = newFrame;
    }
    else {
        Frame* current = *movie;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newFrame;
    }
}

// Function to remove a frame from the movie
void removeFrame(Frame** movie) {
    if (*movie == NULL) {
        printf("The movie is empty!\n");
        return;
    }

    char name[20];
    printf("Enter the name of the frame you wish to erase:\n");
    scanf("%s", name);

    if (strcmp((*movie)->name, name) == 0) {
        Frame* temp = *movie;
        *movie = (*movie)->next;
        free(temp);
        printf("Frame '%s' has been removed.\n", name);
        return;
    }

    Frame* current = *movie;
    while (current->next != NULL) {
        if (strcmp(current->next->name, name) == 0) {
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
void changeFrameIndex(Frame** head) {
    if (*head == NULL) {
        printf("The list of frames is empty.\n");
        return;
    }

    char frameName[20];
    int newIndex;

    printf("Enter the name of the frame: ");
    scanf("%19s", frameName);

    // Find the frame
    Frame* prevFrame = NULL;
    Frame* currentFrame = *head;
    while (currentFrame != NULL) {
        if (strcmp(currentFrame->name, frameName) == 0) {
            break;
        }
        prevFrame = currentFrame;
        currentFrame = currentFrame->next;
    }

    if (currentFrame == NULL) {
        printf("Frame '%s' does not exist.\n", frameName);
        return;
    }

    printf("Enter the new index in the movie you wish to place the frame: ");
    scanf("%d", &newIndex);

    // Count the number of frames
    int frameCount = 0;
    Frame* temp = *head;
    while (temp != NULL) {
        frameCount++;
        temp = temp->next;
    }

    if (newIndex < 1 || newIndex > frameCount) {
        printf("Invalid index. The index must be between 1 and %d.\n", frameCount);
        return;
    }

    // If the frame is already at the desired index, no need to perform any operations
    if (prevFrame == NULL && newIndex == 1) {
        printf("The frame '%s' is already at the desired index.\n", frameName);
        return;
    }

    // Remove the frame from the list
    if (prevFrame == NULL) {
        *head = currentFrame->next;
    }
    else {
        prevFrame->next = currentFrame->next;
    }

    // Insert the frame at the desired index
    temp = *head;
    if (newIndex == 1) {
        currentFrame->next = *head;
        *head = currentFrame;
    }
    else {
        int count = 2;
        while (count < newIndex) {
            temp = temp->next;
            count++;
        }
        currentFrame->next = temp->next;
        temp->next = currentFrame;
    }

    printf("Frame '%s' has been moved to index %d.\n", frameName, newIndex);
}


// Function to change the duration of a frame in the movie
void changeFrameDuration(Frame* movie) {
    if (movie == NULL) {
        printf("The movie is empty!\n");
        return;
    }

    char name[20];
    printf("Enter the name of the frame:\n");
    scanf("%s", name);

    Frame* current = movie;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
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
void changeAllFrameDurations(Frame* movie) {
    if (movie == NULL) {
        printf("The movie is empty!\n");
        return;
    }

    int newDuration;
    printf("Enter the duration for all frames:\n");
    scanf("%d", &newDuration);

    Frame* current = movie;
    while (current != NULL) {
        current->duration = newDuration;
        current = current->next;
    }

    printf("Duration for all frames has been changed to %d ms.\n", newDuration);
}

// Function to list all frames in the movie
void listFrames(Frame* movie) {
    if (movie == NULL) {
        printf("The movie is empty!\n");
        return;
    }

    printf("Name\t\tDuration\tPath\n");
    Frame* current = movie;
    while (current != NULL) {
        printf("%s\t\t%d ms\t\t%s\n", current->name, current->duration, current->path);
        current = current->next;
    }
}

// Function to play the movie once
void playMovieOnce(Frame * movie) {
    if (movie == NULL) {
        printf("The movie is empty!\n");
        return;
    }

    printf("Playing the movie...\n");

    cvNamedWindow("Movie", CV_WINDOW_NORMAL);

    Frame* current = movie;
    while (current != NULL) {
        printf("Frame: %s\n", current->name);

        // Read the frame image using OpenCV
        IplImage* frameImage = cvLoadImage(current->path, CV_LOAD_IMAGE_COLOR);
        if (frameImage == NULL) {
            printf("Error loading frame image: %s\n", current->path);
            current = current->next;
            continue;
        }

        // Display the frame image
        cvShowImage("Movie", frameImage);

        // Wait for the specified duration
        int key = cvWaitKey(current->duration);
        if (key == 27) {  // Escape key
            break;
        }

        current = current->next;
    }

    cvDestroyWindow("Movie");

    printf("End of movie.\n");
}

// Function to play the movie
void playMovie(Frame* movie) {
    if (movie == NULL) {
        printf("The movie is empty!\n");
        return;
    }

    printf("Playing the movie...\n");

    cvNamedWindow("Movie", CV_WINDOW_NORMAL);

    Frame* current = movie;
    int loop = 1;  // Flag to control the loop
    while (current != NULL && loop) {
        printf("Frame: %s\n", current->name);

        // Read the frame image using OpenCV
        IplImage* frameImage = cvLoadImage(current->path, CV_LOAD_IMAGE_COLOR);
        if (frameImage == NULL) {
            printf("Error loading frame image: %s\n", current->path);
            current = current->next;
            continue;
        }

        // Display the frame image
        cvShowImage("Movie", frameImage);

        // Wait for the specified duration
        int key = cvWaitKey(current->duration);
        if (key == 27) {  // Escape key
            break;
        }
        else if (key == 99) {  // 'c' key
            loop = 0;  // Stop playing the movie
        }

        current = current->next;
        if (current == NULL && loop) {
            current = movie;  // Start the movie again if it's set to loop
        }
    }

    cvDestroyWindow("Movie");

    printf("End of movie.\n");
}

// Function to save the project to a file
void saveProject(Frame* movie) {
    if (movie == NULL) {
        printf("The movie is empty. Nothing to save.\n");
        return;
    }

    char filePath[200];
    printf("Where to save the project? Enter a full path and file name:\n");

    getchar();
    fgets(filePath, sizeof(filePath), stdin);
    filePath[strcspn(filePath, "\n")] = '\0';  // Remove the trailing newline character

    FILE* file = fopen(filePath, "wb");  // Open the file for writing in binary mode
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    Frame* current = movie;
    while (current != NULL) {
        fwrite(current, sizeof(Frame), 1, file);
        current = current->next;
    }

    fclose(file);
    printf("File saved successfully.\n");
}


// Function to load a project from a file
Frame* loadProject() {
    char filePath[200];
    printf("Enter the path to the project file:\n");
    getchar();
    fgets(filePath, sizeof(filePath), stdin);
    filePath[strcspn(filePath, "\n")] = '\0';  // Remove the trailing newline character

    FILE* file = fopen(filePath, "rb");  // Open the file for reading in binary mode
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return NULL;
    }

    Frame* movie = NULL;
    Frame* current = NULL;

    while (1) {
        Frame* newFrame = createFrame();
        int bytesRead = fread(newFrame, sizeof(Frame), 1, file);

        if (bytesRead == 0) {
            free(newFrame);
            break;  // Reached the end of the file
        }

        newFrame->next = NULL;

        if (movie == NULL) {
            movie = newFrame;
            current = newFrame;
        }
        else {
            current->next = newFrame;
            current = current->next;
        }
    }

    fclose(file);
    printf("Project loaded successfully.\n");

    return movie;
}

// Function to get the index of the last frame in the movie
int getIndex(Frame* movie) {
    int count = 0;
    Frame* current = movie;
    while (current != NULL) 
    {
        count++;
        current = current->next;
    }
    return count;
}

int main() 
{
    Frame* movie = NULL;

    printf("Welcome to Magshimim Movie Maker!\n");
    printf("What would you like to do?\n");
    printf("[0] Create a new project\n");
    printf("[1] Load existing project\n");

    int choice = 0;
    do {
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


    while (1) {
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
        if (scanf("%d", &choice) != 1) {
            // Invalid input, clear the input buffer
            while (getchar() != '\n') {}
            printf("Invalid choice. Please enter a valid integer.\n");
            continue;
        }

        switch (choice) {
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
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
