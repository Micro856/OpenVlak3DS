#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "logic.hpp"

using namespace std;

void collision_exit (pair < pair < int, int >, bool > exit, vector< pair < pair < int, int >, string > > train, PrintConsole* console) {
    if ( train[0].first.first == exit.first.first && train[0].first.second == exit.first.second ) {
        consoleSelect(console);
        if ( exit.second == false ) {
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

void collision_wall (vector< pair < int, int > > wall, vector< pair < pair < int, int >, string > > train, PrintConsole* console) {
    int size = wall.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].first.first == wall[i].first && train[0].first.second == wall[i].second ) {
            consoleSelect(console);
            cout << "CRASH!" << endl;
        }
    }
}

void open_door (vector< pair < pair < int, int >, string > > food, pair < pair < int, int >, bool >& exit) {
    int size = food.size();
    if (size == 0) {
        exit.second = true;
    }
}

