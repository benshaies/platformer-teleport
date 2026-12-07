#include "../include/level.h"
#include "stdlib.h"
#include <raylib.h>
#include <stdio.h>

#define STB_PERLIN_IMPLEMENTION
#include "../include/stb_perlin.h"

#define WORLD_WIDTH 4200
#define WORLD_HEIGHT 1200


IVec2 checkIndex[10];
SB_IntArray solidBlockList;

int groundHeights[WORLD_WIDTH] = {0};


float NoiseRange(float x, float freq, int seed, float lo, float hi){
  
  float n = stb_perlin_noise3_seed(x * freq, 0.5f, 0.5f, 0, 0, 0, seed);
  
  n *= 1.5f;
  float t = (n + 1.0f) * 0.5f;
  if((t < 0.0f)) t = 0.0f;
  if(t > 1.0f) t = 1.0f;

  return lo + t * (hi - lo);
}

void setGroundLevel(SB_Level *level){
  for(int x = 0; x < level->layer[0].cols; x++){
    
    int yValue = NoiseRange((float)x, 0.05f, 1234, 10, 50);
    groundHeights[x] = yValue;
    level->layer->data[yValue][x] = BLOCK_GRASS;
  }
}

void fillInWorld(SB_Level *level){
  
  for(int x = 0; x < level->layer[0].cols; x++){
    
    for(int y = groundHeights[x] + 1; y < WORLD_HEIGHT; y++){
      int ran = GetRandomValue(1, 8);
      int tile = BLOCK_DIRT;
 
      if(y < 600 && ran == 8){
        tile = BLOCK_STONE;
      }
      else if(y > 600 && ran != 8){
        tile = BLOCK_STONE;
      }

      level->layer[0].data[y][x] = tile;
    }
  }
}

void generateWorld(SB_Level *level){
  
  setGroundLevel(level);
  fillInWorld(level);
  
}

void levelInit() {

  // Collision check indexes
  checkIndex[0] = (IVec2){0, -1};
  checkIndex[1] = (IVec2){1, 0};
  checkIndex[2] = (IVec2){1, 1};
  checkIndex[3] = (IVec2){0, 2};
  checkIndex[4] = (IVec2){-1, 1};
  checkIndex[5] = (IVec2){-1, 0};
  checkIndex[6] = (IVec2){-1, -1}; // top-left
  checkIndex[7] = (IVec2){1, -1};  // top-right
  checkIndex[8] = (IVec2){-1, 2};  // bottom-left
  checkIndex[9] = (IVec2){1, 2};   // bottom-right

}

void levelUpdate(SB_Level *world, Vector2 worldMouse) {
  
  if(IsMouseButtonDown(MOUSE_LEFT_BUTTON)){
    int x = worldMouse.x / DRAW_TILE_SIZE;
    int y = worldMouse.y / DRAW_TILE_SIZE;
    int tileValue = world->layer[WRLD_LYR].data[y][x];

    bool solid = isSolidBlock(tileValue);
    
    if(world->layer[DMG_LYR].data[y][x] >= blockDefs[tileValue].health && solid){
      world->layer[WRLD_LYR].data[y][x] = -1;
    }
    printf("%d\n",world->layer[1].data[y][x]);
  }
  
}

void levelDraw() {}

bool isSolidBlock(int value){
  if(blockDefs[value].solid){
    return true;
  }
  else{
    return false;
  }
}

Collision GetNearbyCollisionRecs(SB_Level level, Rectangle playerRec){
  
  Collision col = {0};
  int count = 0;

  
  //Get current player index
  int iY = playerRec.y / DRAW_TILE_SIZE;
  int iX = (playerRec.x + (playerRec.width/2)) / DRAW_TILE_SIZE;
  
  int **arr = level.layer[0].data;
  
  // Looping through index  checks
  for(int i = 0; i < 10; i++){
    
    // Index we are checking
    IVec2 check = {iX + checkIndex[i].x, iY + checkIndex[i].y};
    if(check.x < 0 || check.x >= level.layer->cols || check.y < 0 || check.y >= level.layer->rows){
      continue;
    } 

    // Loop through collision tile values
    if(isSolidBlock(arr[check.y][check.x])){
        // Find a collision rectangle slot
        if(count < COL_REC_NUM){
          col.rec[count] = (Rectangle){check.x * DRAW_TILE_SIZE, check.y * DRAW_TILE_SIZE, DRAW_TILE_SIZE, DRAW_TILE_SIZE};
          col.active[count] = true;
          count++;
        }
    } 
  }

  return col;
 
}

bool destroyTile(SB_Level *level, IVec2 index){
  if(isSolidBlock(level->layer->data[index.y][index.x])){
    level->layer->data[index.y][index.x] = BLOCK_AIR;
    return true;
  }
  
}




