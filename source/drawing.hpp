#ifndef VLAK_DRAWING
#define VLAK_DRAWING

#include <vector>
#include <utility>

#include "game_objects.hpp"

using namespace std;

void draw_border (vector< BoardWall > vector, PrintConsole& console);
void draw_exit (Exit exit, PrintConsole& console);
void draw_train (vector< PlayerObject > vector, PrintConsole& console);
void draw_food (vector< FoodObject > vector, PrintConsole& console);

#endif