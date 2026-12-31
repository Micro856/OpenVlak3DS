#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "drawing.hpp"

using namespace std;

void draw_border (vector< pair < int, int > > vector, PrintConsole& console) {
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].second;
        int y = vector[i].first;
        console.cursorX = x + 2;
        console.cursorY = y + 2;
        cout << "#";
    }
}

void draw_exit (pair < pair < int, int >, bool > exit, PrintConsole& console) {
    int x = exit.first.second;
    int y = exit.first.first;
    console.cursorX = x + 2;
    console.cursorY = y + 2;
    if ( exit.second ) {
        cout << " ";
    } else {
        cout << "E";
    }
}

void draw_train (vector< pair < pair < int, int >, string > > vector, PrintConsole& console) {
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].first.second;
        int y = vector[i].first.first;
        console.cursorX = x + 2;
        console.cursorY = y + 2;
        if ( vector[i].second == "engine" ) {
            cout << "*";
        } else if ( vector[i].second == "collect" ) {
            cout << "@";
        }
    }
}