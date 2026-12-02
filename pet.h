#ifndef petH
#define petH

#include "raylib.h"

typedef enum {
    idle,
    walking,
    happy,
    held,
    listen,
    sleep,
    held,
    fall,
    error,
    speak,
    train,
    think
} State;

typedef struct {
    float x;
    float y;
    int direction;
    Vector2 grabOffset;
    State state;
    int frame;
    float energy;
    float boredom;
    float mood;
    float trust; //short term not useful
} Pet;


#endif