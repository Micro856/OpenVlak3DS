#ifndef VLAK_DRAWING
#define VLAK_DRAWING

#include <vector>
#include <utility>
using namespace std;

void draw_border (vector< pair < int, int > > vector, PrintConsole& console);
void draw_exit (pair < pair < int, int >, bool > exit, PrintConsole& console);
void draw_train (vector< pair < pair < int, int >, string > > vector, PrintConsole& console);

#endif