#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "logic.hpp"
#include "game_objects.hpp"
#include "lvl_file_operations.hpp"

using namespace std;

void collision_exit (Exit exit, vector< PlayerObject > train, PrintConsole* console, Board& level, int& id, vector<string> lvl_list, bool& game_begun, Position& last_position) {
    if ( train[0].y == exit.y && train[0].x == exit.x ) {
        consoleSelect(console);
        if ( exit.state == false ) {
            game_begun = false;
            Position empty;
            last_position = empty;
            cout << "CRASH!" << endl;
            level = load_level (lvl_list[id - 1]);
        } else {
            game_begun = false;
            Position empty;
            last_position = empty;
            cout << "YOU WIN!" << endl;
            id++;
            level = load_level (lvl_list[id - 1]);
        }
    }
}

void collision_food (vector< FoodObject >& food, vector< PlayerObject >& train, PrintConsole* console, Position last_position) {
    int size = food.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].y == food[i].y && train[0].x == food[i].x) {
            consoleSelect(console);
            cout << "YUM!" << endl;
            PlayerObject new_entry;
            new_entry.type = food[i].type;
            new_entry.direction = last_position.direction;
            new_entry.x = last_position.x;
            new_entry.y = last_position.y;
            food.erase (food.begin() + i);
            train.push_back (new_entry);
        }
    }   
}

void collision_wall (vector< BoardWall > wall, vector< PlayerObject > train, PrintConsole* console, Board& level, int id, vector<string> lvl_list, bool& game_begun, Position& last_position) {
    int size = wall.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].y == wall[i].y && train[0].x == wall[i].x ) {
            consoleSelect(console);
            game_begun = false;
            Position empty;
            last_position = empty;
            cout << "CRASH!" << endl;
            level = load_level (lvl_list[id - 1]);
        }
    }
}

void collision_train (vector< PlayerObject > train, PrintConsole* console, Board& level, int id, vector<string> lvl_list, bool& game_begun, Position& last_position) {
    int size = train.size();
    for (int i = 1; i < size; i++) {
        if ( train[0].y == train[i].y && train[0].x == train[i].x ) {
            consoleSelect(console);
            game_begun = false;
            Position empty;
            last_position = empty;
            cout << "CRASH!" << endl;
            level = load_level (lvl_list[id - 1]);
        }
    }
}

void open_door (vector< FoodObject > food, Exit& exit) {
    int size = food.size();
    if (size == 0) {
        exit.state = true;
    }
}

void movement ( vector< PlayerObject >& train, int width, int height, Position& last_position) {
    PlayerObject position = train[0];
    last_position.x = position.x;
    last_position.y = position.y;
    last_position.direction = position.direction;
    if ( train[0].direction == 'N' ) {
        train[0].y--;
        if ( train[0].y < 0 ) {
            train[0].y = height - 1;
        }
    } else if ( train[0].direction == 'S') {
        train[0].y++;
        if ( train[0].y >= height ) {
            train[0].y = 0;
        }
    } else if ( train[0].direction == 'W' ) {
        train[0].x--;
        if ( train[0].x < 0 ) {
            train[0].x = width - 1;
        }
    } else if ( train[0].direction == 'E' ) {
        train[0].x++;
        if ( train[0].x >= width ) {
            train[0].x = 0;
        }
    }
    int size = train.size();
    for (int i = 1; i < size; i++) {
        PlayerObject tmp = train[i];
        train[i].x = position.x;
        last_position.x = position.x;
        train[i].y = position.y;
        last_position.y = position.y;
        train[i].direction = position.direction;
        last_position.direction = position.direction;
        position = tmp;
    }
}

