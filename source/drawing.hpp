#ifndef VLAK_DRAWING
#define VLAK_DRAWING

#include <vector>
#include <utility>

#include "game_objects.hpp"

using namespace std;

void draw_border (vector< BoardWall > vector);
void draw_exit (Exit exit);
void draw_train (vector< PlayerObject > vector);
void draw_food (vector< FoodObject > vector);

#endif