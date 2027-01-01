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

void collision_train (vector< PlayerObject > train, PrintConsole* console) {
    int size = train.size();
    for (int i = 1; i < size; i++) {
        if ( train[0].y == train[i].y && train[0].x == train[i].x ) {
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

void movement ( vector< PlayerObject >& train, BoardWall dimentions) {
    PlayerObject position = train[0];
    if ( train[0].direction == 'N' ) {
        train[0].y--;
        if ( train[0].y < 0 ) {
            train[0].y = dimentions.y - 1;
        }
    } else if ( train[0].direction == 'S') {
        train[0].y++;
        if ( train[0].y >= dimentions.y ) {
            train[0].y = 0;
        }
    } else if ( train[0].direction == 'W' ) {
        train[0].x--;
        if ( train[0].x < 0 ) {
            train[0].x = dimentions.x- 1;
        }
    } else if ( train[0].direction == 'E' ) {
        train[0].x++;
        if ( train[0].x >= dimentions.x ) {
            train[0].x = 0;
        }
    }
    int size = train.size();
    for (int i = 1; i < size; i++) {
        PlayerObject tmp = train[i];
        train[i].x = position.x;
        train[i].y = position.y;
        train[i].direction = position.direction;
        position = tmp;
    }
}

