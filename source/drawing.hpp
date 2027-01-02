#ifndef VLAK_DRAWING
#define VLAK_DRAWING

#include <vector>
#include <utility>

#include "game_objects.hpp"

using namespace std;

void draw_border (vector< BoardWall > vector, int tile_size);
void draw_exit (Exit exit, int tile_size);
void draw_train (vector< PlayerObject > vector, int tile_size);
void draw_food (vector< FoodObject > vector, int tile_size);

#endif