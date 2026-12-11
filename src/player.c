#include "../include/player.h"

#include <raylib.h>
#include <stdio.h>

#define MINE_RADIUS 5

Player player;
float dt;

float miningDamage = 0;

SB_ParticleSystem ps;

void playerInit() {
  player.rec = (Rectangle){2000, 500, 45, 100};
  player.vel = (Vector2){0, 0};
  player.xInput = 0;

  player.grounded = false;
  player.jumpPressed = false;

  player.speed = 250;
  player.jumpStrenght = -400;

  player.tileHoverRec = (Rectangle){0};
  player.mouseIndex = (IVec2){0,0};
  player.miningDamage = 20.0f;

  player.inv = inventoryInit(8, 6);
  player.sMousePos = (Vector2){0,0};
  player.wMousePos = (Vector2){0,0};
}

float MoveToward(float current, float target, float maxDelta) {
  if (current < target) {
    current += maxDelta;
    if (current > target)
      current = target;
  } else if (current > target) {
    current -= maxDelta;
    if (current < target)
      current = target;
  }
  return current;
}

float clmp(float current, float max, float min) {
  if (current > max) {
    return max;
  } else if (current < min) {
    return min;
  } else {
    return current;
  }
}

void playerInput() {

  if (IsKeyDown(KEY_D)) {
    player.xInput = 1;
  } else if (IsKeyDown(KEY_A)) {
    player.xInput = -1;
  } else {
    player.xInput = 0;
  }

  if (IsKeyPressed(KEY_SPACE)) {
    player.jumpPressed = true;
  }
}

void velocityUpdate() {
  float targetX = player.xInput * player.speed;
  player.vel.x = MoveToward(player.vel.x, targetX, 2500 * dt);

  player.vel.y += GRAVITY * dt;

  if (player.jumpPressed && player.grounded) {
    player.vel.y = player.jumpStrenght;
  }
}

float moveX(Collision col) {
  for (int i = 0; i < COL_REC_NUM; i++) {
    if(!col.active[i]){
      continue;
    }
    float newX = player.rec.x + (player.vel.x * dt);
    Rectangle newRec = {newX, player.rec.y, player.rec.width,
                        player.rec.height};

    Rectangle overlap = GetCollisionRec(newRec, col.rec[i]);
    
    // Checks to make sure it is a horizontal collision
    if (CheckCollisionRecs(newRec, col.rec[i])) {
      if (player.vel.x > 0) {
        player.vel.x = 0;
        return col.rec[i].x - player.rec.width;
      } else if (player.vel.x < 0) {
        player.vel.x = 0;
        return col.rec[i].x + col.rec[i].width;
      }
    }
  }

  return player.rec.x + (player.vel.x * dt);
}

float moveY(Collision col) {
  for (int i = 0; i < COL_REC_NUM; i++) {
    if(!col.active[i]){
      continue;
    }
    float newY = player.rec.y + (player.vel.y * dt);
    Rectangle newRec = {player.rec.x, newY, player.rec.width,
                        player.rec.height};

    Rectangle overlap = GetCollisionRec(newRec, col.rec[i]);

    if (CheckCollisionRecs(newRec, col.rec[i])) {
      if (player.vel.y > 0) {
        player.vel.y = 0;
        player.grounded = true;
        player.jumpPressed = false;
        return col.rec[i].y - player.rec.height;

      } else if (player.vel.y < 0) {
        player.vel.y = 0;
        return col.rec[i].y + col.rec[i].height;
      }
    }
  }
  player.grounded = false;
  return player.rec.y + (player.vel.y * dt);
}

void playerMovement(Collision col) {
  player.grounded = false;


  player.rec.y = moveY(col);
  player.rec.x = moveX(col);
}

void playerInteraction(SB_Level *world){
  

  player.mouseIndex.x = player.wMousePos.x / DRAW_TILE_SIZE;
  player.mouseIndex.y = player.wMousePos.y / DRAW_TILE_SIZE;
  
  // Finding and creating hover tile for player
  IVec2 playerIndex; 
  playerIndex.x = player.rec.x / DRAW_TILE_SIZE;
  playerIndex.y = player.rec.y / DRAW_TILE_SIZE;

  int maxX = playerIndex.x + MINE_RADIUS;
  int minX = playerIndex.x - MINE_RADIUS;

  int maxY = playerIndex.y + MINE_RADIUS;
  int minY = playerIndex.y - MINE_RADIUS;

  if(player.mouseIndex.x < minX) player.mouseIndex.x = minX;
  if(player.mouseIndex.x > maxX) player.mouseIndex.x = maxX;

  if(player.mouseIndex.y < minY) player.mouseIndex.y = minY;
  if(player.mouseIndex.y > maxY) player.mouseIndex.y = maxY;

  if((player.mouseIndex.x >= 0 && player.mouseIndex.y >= 0 )){
    if(isSolidBlock(world->layer[WRLD_LYR].data[player.mouseIndex.y][player.mouseIndex.x])){
      player.tileHoverRec = (Rectangle){player.mouseIndex.x * DRAW_TILE_SIZE, player.mouseIndex.y * DRAW_TILE_SIZE, DRAW_TILE_SIZE, DRAW_TILE_SIZE};
    }
    else{
      player.tileHoverRec = (Rectangle){0};
    }
  }

  // Damaging the world
  if(IsMouseButtonDown(MOUSE_LEFT_BUTTON) && isSolidBlock(world->layer[WRLD_LYR].data[player.mouseIndex.y][player.mouseIndex.x])){

    miningDamage += player.miningDamage * GetFrameTime();

    SB_ParticleSystem_Spawn(
      &ps,
      (Vector2){player.mouseIndex.x * DRAW_TILE_SIZE, player.mouseIndex.y * DRAW_TILE_SIZE},
      GetRandomValue(1, 3),
      BLACK,
      (Vector2){GetRandomValue(-3, 3), GetRandomValue(2, 5)},
      GetRandomValue(3, 5)
    );

    if(miningDamage >= 1){
      world->layer[DMG_LYR].data[player.mouseIndex.y][player.mouseIndex.x] += miningDamage;
      miningDamage = 0;
    }

  }

}

void playerUpdate(Collision col, Vector2 worldMouse, SB_Level *world, Vector2 screenMouse) {
  dt = GetFrameTime();
  player.sMousePos = screenMouse;
  player.wMousePos = worldMouse;
  SB_ParticleSystem_Update(&ps);

  playerInput();    // Gets player input
  velocityUpdate(); // Uses player input to updatye velocity
  playerMovement(col); // Uses velocity and collision recs to move and resolve collisions

  playerInteraction(world);

  if(IsKeyPressed(KEY_TAB)){
    player.inv.display = !player.inv.display;
  }

  inventoryUpdate(&player.inv);
}

void playerDraw() { 
  DrawRectangleRec(player.rec, BLACK); 

  if(player.tileHoverRec.width > 0){
    DrawRectangleLinesEx(player.tileHoverRec, 1.0, GOLD);
  }
  
  SB_ParticleSystem_Draw(&ps);

}

void playerInventoryDraw(){
  inventoryDraw(player.inv, player.sMousePos);
}
