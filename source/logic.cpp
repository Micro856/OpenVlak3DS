#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "logic.hpp"
#include "game_objects.hpp"

using namespace std;

void collision_exit (Exit exit, vector< pair < pair < int, int >, string > > train, PrintConsole* console) {
    if ( train[0].first.first == exit.y && train[0].first.second == exit.x ) {
        consoleSelect(console);
        if ( exit.state == false ) {
            cout << "CRASH!" << endl;
        } else {
            cout << "YOU WIN!" << endl;
        }
    }
}

void collision_food (vector< pair < pair < int, int >, string > >& food, vector< pair < pair < int, int >, string > >& train, PrintConsole* console) {
    int size = food.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].first.first == food[i].first.first && train[0].first.second == food[i].first.second) {
            consoleSelect(console);
            cout << "YUM!" << endl;
            pair < pair < int, int >, string > new_car = food[i];
            food.erase (food.begin() + i);
            train.push_back (food[i]);
        }
    }   
}

void collision_wall (vector< BoardWall > wall, vector< pair < pair < int, int >, string > > train, PrintConsole* console) {
    int size = wall.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].first.first == wall[i].y && train[0].first.second == wall[i].x ) {
            consoleSelect(console);
            cout << "CRASH!" << endl;
        }
    }
}

void open_door (vector< pair < pair < int, int >, string > > food, Exit& exit) {
    int size = food.size();
    if (size == 0) {
        exit.state = true;
    }
}

