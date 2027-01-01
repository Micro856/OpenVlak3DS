#ifndef VLAK_LEVEL
#define VLAK_LEVEL

#include "game_objects.hpp"

using namespace std;

struct Board {
    vector<BoardWall> border;
    Exit exit;
    vector<FoodObject> food;
    vector<PlayerObject> train;
    int width;
    int height;
};

vector<string> get_levels (string path);
Board load_level (string path);

#endif