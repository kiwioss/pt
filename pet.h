#ifndef petH
#define petH

#include "raylib.h"

typedef enum {
    idle,
    walk,
    happy,
    held,
    listen,
    sleep,
    fall,
    error,
    speak,
    train,
    think,
    stateCount,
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

void updatePet(Pet *pet, float delta);  //declaration only

void drawPet(Pet *pet);

#endif