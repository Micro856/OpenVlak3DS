#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "logic.hpp"
#include "game_objects.hpp"

using namespace std;

void collision_exit (Exit exit, vector< PlayerObject > train, PrintConsole* console) {
    if ( train[0].y == exit.y && train[0].x == exit.x ) {
        consoleSelect(console);
        if ( exit.state == false ) {
            cout << "CRASH!" << endl;
        } else {
            cout << "YOU WIN!" << endl;
        }
    }
}

void collision_food (vector< FoodObject >& food, vector< PlayerObject >& train, PrintConsole* console) {
    int size = food.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].y == food[i].y && train[0].x == food[i].x) {
            consoleSelect(console);
            cout << "YUM!" << endl;
            PlayerObject new_entry;
            new_entry.type = food[i].type;
            new_entry.direction = train[train.size() - 1].direction;
            if ( new_entry.direction == 'N' ) {
                new_entry.x = train[train.size() - 1].x;
                new_entry.y = train[train.size() - 1].y - 1;
            } else if ( new_entry.direction == 'S' ) {
                new_entry.x = train[train.size() - 1].x;
                new_entry.y = train[train.size() - 1].y + 1;
            } else if ( new_entry.direction == 'W' ) {
                new_entry.x = train[train.size() - 1].x + 1;
                new_entry.y = train[train.size() - 1].y;
            } else if ( new_entry.direction == 'E' ) {
                new_entry.x = train[train.size() - 1].x - 1;
                new_entry.y = train[train.size() - 1].y;
            }
            food.erase (food.begin() + i);
            train.push_back (new_entry);
        }
    }   
}

void collision_wall (vector< BoardWall > wall, vector< PlayerObject > train, PrintConsole* console) {
    int size = wall.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].y == wall[i].y && train[0].x == wall[i].x ) {
            consoleSelect(console);
            cout << "CRASH!" << endl;
        }
    }
}

void open_door (vector< FoodObject > food, Exit& exit) {
    int size = food.size();
    if (size == 0) {
        exit.state = true;
    }
}

