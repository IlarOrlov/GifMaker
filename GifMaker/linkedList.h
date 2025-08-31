#ifndef LINKEDLIST_H
#define LINKEDLIST_H

// Structure to represent a frame
typedef struct Frame 
{
    char name[20];
    int duration;
    char path[100];
    struct Frame* next;
} Frame;

#endif