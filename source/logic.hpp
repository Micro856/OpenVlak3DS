#ifndef VLAK_LOGIC
#define VLAK_LOGIC

#include <vector>
#include <utility>

#include "game_objects.hpp"
#include "lvl_file_operations.hpp"

using namespace std;

void collision_exit (Exit exit, vector< PlayerObject > train, PrintConsole* console, Board& level, int& id, vector<string> lvl_list, bool& game_begun, Position& last_position);
void collision_food (vector< FoodObject >& food, vector< PlayerObject >& train, PrintConsole* console, Position last_position);
void collision_wall (vector< BoardWall > wall, vector< PlayerObject > train, PrintConsole* console, Board& level, int id, vector<string> lvl_list, bool& game_begun, Position& last_position);
void collision_train (vector< PlayerObject > train, PrintConsole* console, Board& level, int id, vector<string> lvl_list, bool& game_begun, Position& last_position);
void open_door (vector< FoodObject > food, Exit& exit);
void movement ( vector< PlayerObject >& train, int width, int height, Position& last_position);

#endif