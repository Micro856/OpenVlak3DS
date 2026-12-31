#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>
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

void colission_exit (pair < pair < int, int >, bool > exit, vector< pair < pair < int, int >, string > > train, PrintConsole* console) {
    if ( train[0].first.first == exit.first.first && train[0].first.second == exit.first.second ) {
        consoleSelect(console);
        if ( exit.second == false ) {
            cout << "CRASH!" << endl;
        } else {
            cout << "YOU WIN!" << endl;
        }
    }
}

void colission_food (vector< pair < pair < int, int >, string > >& food, vector< pair < pair < int, int >, string > >& train, PrintConsole* console) {
    int size = food.size();
    for (int i = 0; i < size; i++) {
        if ( train[0].first.first == food[i].first.first && train[0].first.second == food[i].first.second) {
            consoleSelect(console);
            cout << "YUM!" << endl;
            food.erase (food.begin() + i);
        }
    }   
}

void colission_wall (vector< pair < int, int > > wall, vector< pair < pair < int, int >, string > > train, PrintConsole* console) {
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

int main () {
    vector< pair < int, int > > border = { {0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}, {0, 8}, {0, 9}, {0, 10}, {0, 11}, {0, 12}, {0, 13}, {0, 14}, {0, 15}, {0, 16}, {0, 17}, {0, 18}, {0, 19}, {1, 0}, {1, 19}, {2, 0}, {2, 19}, {3, 0}, {3, 19}, {4, 0}, {4, 19}, {5, 0}, {5, 19}, {6, 0}, {6, 19}, {7, 0}, {7, 19}, {8, 0}, {8, 19}, {9, 0}, {10, 0}, {10, 19}, {11, 0}, {11, 1}, {11, 2}, {11, 3}, {11, 4}, {11, 5}, {11, 6}, {11, 7}, {11, 8}, {11, 9}, {11, 10}, {11, 11}, {11, 12}, {11, 13}, {11, 14}, {11, 15}, {11, 16}, {11, 17}, {11, 18}, {11, 19} };
    pair < pair < int, int >, bool > exit = { { 9, 19 }, false };
    vector< pair < pair < int, int >, string > > train = { { { 5, 1 }, "engine" } };
    vector< pair < pair < int, int >, string > > food = { { { 2, 4 }, "collect" }, { { 2, 5 }, "collect" }, { { 2, 6 }, "collect" }, { { 2, 7 }, "collect" }, { { 2, 8 }, "collect" }, { { 2, 9 }, "collect" }, { { 2, 10 }, "collect" }, { { 2, 11 }, "collect" }, { { 2, 12 }, "collect" }, { { 2, 13 }, "collect" }, { { 2, 14 }, "collect" }, { { 2, 15 }, "collect" }, { { 5, 6 }, "collect" }, { { 5, 7 }, "collect" }, { { 5, 8 }, "collect" }, { { 5, 9 }, "collect" }, { { 5, 10 }, "collect" }, { { 5, 11 }, "collect" }, { { 5, 12 }, "collect" }, { { 5, 13 }, "collect" }, { { 8, 8 }, "collect" }, { { 8, 9 }, "collect" }, { { 8, 10 }, "collect" }, { { 8, 11 }, "collect" } };

    gfxInitDefault ();
    PrintConsole game;
    PrintConsole log;
    consoleInit (GFX_TOP, &game);
    consoleInit (GFX_BOTTOM, &log);

    while (aptMainLoop ()) {
        gspWaitForVBlank ();
        gfxSwapBuffers ();
        hidScanInput ();

        colission_exit (exit, train, &log);
        colission_wall (border, train, &log);
        colission_food (food, train, &log);

        open_door (food, exit);

        consoleSelect (&game);
        consoleClear ();
        draw_border (border, game);
        draw_exit (exit, game);
        draw_train (food, game);
        draw_train (train, game);

        u32 kDown = hidKeysDown ();
        if (kDown & KEY_START) {
            break;
        }
        if (kDown & KEY_DUP) {
            train[0].first.first--;
        }
        if (kDown & KEY_DDOWN) {
            train[0].first.first++;
        }
        if (kDown & KEY_DLEFT) {
            train[0].first.second--;
        }
        if (kDown & KEY_DRIGHT) {
            train[0].first.second++;
        }
    }

    gfxExit ();
    return 0;
}