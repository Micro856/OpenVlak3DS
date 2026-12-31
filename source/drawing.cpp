#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "drawing.hpp"
#include "game_objects.hpp"

using namespace std;

void draw_border (vector< BoardWall > vector, PrintConsole& console) {
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x;
        int y = vector[i].y;
        console.cursorX = x + 2;
        console.cursorY = y + 2;
        cout << "#";
    }
}

void draw_exit (Exit exit, PrintConsole& console) {
    int x = exit.x;
    int y = exit.y;
    console.cursorX = x + 2;
    console.cursorY = y + 2;
    if ( exit.state == 0 ) {
        cout << "E";
    } else {
        cout << " ";
    }
}

void draw_train (vector< PlayerObject > vector, PrintConsole& console) {
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x;
        int y = vector[i].y;
        console.cursorX = x + 2;
        console.cursorY = y + 2;
        if ( vector[i].type == "engine" ) {
            cout << "*";
        } else if ( vector[i].type == "collect" ) {
            cout << "@";
        }
    }
}

void draw_food (vector< FoodObject > vector, PrintConsole& console) {
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x;
        int y = vector[i].y;
        console.cursorX = x + 2;
        console.cursorY = y + 2;
        if ( vector[i].type == "engine" ) {
            cout << "*";
        } else if ( vector[i].type == "collect" ) {
            cout << "@";
        }
    }
}