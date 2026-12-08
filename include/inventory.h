#ifndef INVENTORY_H
#define INVENTORY_H
#include "../sblib/include/sblib.h"
#include <raylib.h>

typedef struct{
  bool display;
  SB_IntArray2D arr;
  int hoverX;
  int hoverY;
}Inventory;

Inventory inventoryInit(int width, int height);

void inventoryUpdate(Inventory *inv);

void inventoryDraw(Inventory inv, Vector2 mousePos);

#endif // !INVENTORY_H
