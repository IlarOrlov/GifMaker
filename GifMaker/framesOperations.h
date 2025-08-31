#ifndef FRAMESOPERATIONS_H
#define FRAMESOPERATIONS_H

#include "linkedList.h"

Frame* createFrame();
void addFrame(Frame** movie);
void removeFrame(Frame** movie);
void changeFrameIndex(Frame** movie);
void changeFrameDuration(Frame* movie);
void changeAllFrameDurations(Frame* movie);
void listFrames(Frame* movie);
int getIndex(Frame* movie);

#endif