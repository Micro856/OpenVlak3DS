#ifndef VLAK_LOGIC
#define VLAK_LOGIC

#include <vector>
#include <utility>

#include "game_objects.hpp"

using namespace std;

void collision_exit (Exit exit, vector< pair < pair < int, int >, string > > train, PrintConsole* console);
void collision_food (vector< pair < pair < int, int >, string > >& food, vector< pair < pair < int, int >, string > >& train, PrintConsole* console);
void collision_wall (vector< BoardWall > wall, vector< pair < pair < int, int >, string > > train, PrintConsole* console);
void open_door (vector< pair < pair < int, int >, string > > food, Exit& exit);

#endif