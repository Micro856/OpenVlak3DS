#ifndef VLAK_OBJECTS
#define VLAK_OBJECTS

#include <string>

using namespace std;

struct BoardWall {
    int x;
    int y;
};

struct Exit {
    int x;
    int y;
    bool state;
};

struct FoodObject {
    int x;
    int y;
    string type;
};

struct PlayerObject {
    int x;
    int y;
    char direction;
    string type;
};

struct Position {
    int x;
    int y;
    char direction;
};

#endif