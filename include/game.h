#ifndef GAME_H
#define GAME_H
#include <raylib.h>

#define DRAW_SCALE 5

typedef struct{
  int x;
  int y;
}IVec2;

typedef struct{
}Game;

void gameInit();

void gameUpdate();

void gameDraw();

#endif // !GAME_H
