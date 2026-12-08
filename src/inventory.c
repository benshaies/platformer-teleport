#include "../include/inventory.h"
#include <raylib.h>

#define INV_SPACING 60
#define INVBOX_WIDTH 50

Inventory inventoryInit(int width, int height){
  Inventory inv;
  SB_IntArray2D_Init(&inv.arr, height, width);
  inv.display = false;
  inv.hoverX = -1;
  inv.hoverY = -1;

  return inv;
}

void inventoryUpdate(Inventory *inv){
  if(inv->display){
    
  }

}

void inventoryDraw(Inventory inv, Vector2 mousePos){
  
  if(inv.display){
    for(int y = 0; y < inv.arr.rows; y++){
      for(int x = 0; x < inv.arr.cols; x++){
        
        Rectangle rec = {
          25 + (x * INV_SPACING),
          25 + (y * INV_SPACING),
          INVBOX_WIDTH,
          INVBOX_WIDTH,
        };

        Color boxColor = GOLD;
        float fade = 0.4;

        if(CheckCollisionPointRec(mousePos, rec)){
          rec.width += 15;
          rec.height += 15;
          rec.x -= 7.5;
          rec.y -= 7.5;
          boxColor = BROWN;
          fade = 0.6;
        }
        
        DrawRectangleRounded(rec, 0.6, 1, Fade(boxColor, fade));
        DrawRectangleRoundedLines(rec, 0.6, 1, BLACK);

      }
    }
  }

}
