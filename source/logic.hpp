#ifndef VLAK_LOGIC
#define VLAK_LOGIC

#include <vector>
#include <utility>
using namespace std;

void collision_exit (pair < pair < int, int >, bool > exit, vector< pair < pair < int, int >, string > > train, PrintConsole* console);
void collision_food (vector< pair < pair < int, int >, string > >& food, vector< pair < pair < int, int >, string > >& train, PrintConsole* console);
void collision_wall (vector< pair < int, int > > wall, vector< pair < pair < int, int >, string > > train, PrintConsole* console);
void open_door (vector< pair < pair < int, int >, string > > food, pair < pair < int, int >, bool >& exit);

#endif