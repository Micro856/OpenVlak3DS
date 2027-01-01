#ifndef VLAK_LOGIC
#define VLAK_LOGIC

#include <vector>
#include <utility>

#include "game_objects.hpp"

using namespace std;

void collision_exit (Exit exit, vector< PlayerObject > train, PrintConsole* console);
void collision_food (vector< FoodObject >& food, vector< PlayerObject >& train, PrintConsole* console);
void collision_wall (vector< BoardWall > wall, vector< PlayerObject > train, PrintConsole* console);
void collision_train (vector< PlayerObject > train, PrintConsole* console);
void open_door (vector< FoodObject > food, Exit& exit);
void movement ( vector< PlayerObject >& train, int width, int height);

#endif