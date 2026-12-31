#include <iostream>
#include <vector>
#include <utility>
#include <chrono>

#include <3ds.h>

#include "drawing.hpp"
#include "logic.hpp"
#include "game_objects.hpp"

using namespace std;
using namespace std::chrono;

void movement (vector< pair < pair < int, int >, string > >& train, char direction, pair < int, int > dimentions) {
    pair < int, int > position = train[0].first;
    if ( direction == 'N' ) {
        train[0].first.first--;
        if ( train[0].first.first < 0 ) {
            train[0].first.first = dimentions.first - 1;
        }
    } else if ( direction == 'S') {
        train[0].first.first++;
        if ( train[0].first.first >= dimentions.first ) {
            train[0].first.first = 0;
        }
    } else if ( direction == 'W' ) {
        train[0].first.second--;
        if ( train[0].first.second < 0 ) {
            train[0].first.second = dimentions.second - 1;
        }
    } else if ( direction == 'E' ) {
        train[0].first.second++;
        if ( train[0].first.second >= dimentions.second ) {
            train[0].first.second = 0;
        }
    }
    int size = train.size();
    for (int i = 1; i < size; i++) {
        pair < int, int > tmp = train[i].first;
        train[i].first = position;
        position = tmp;
    }
}

int main () {
    vector< pair < int, int > > borderOld = { {0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}, {0, 8}, {0, 9}, {0, 10}, {0, 11}, {0, 12}, {0, 13}, {0, 14}, {0, 15}, {0, 16}, {0, 17}, {0, 18}, {0, 19}, {1, 0}, {1, 19}, {2, 0}, {2, 19}, {3, 0}, {3, 19}, {4, 0}, {4, 19}, {5, 0}, {5, 19}, {6, 0}, {6, 19}, {7, 0}, {7, 19}, {8, 0}, {8, 19}, {9, 0}, {10, 0}, {10, 19}, {11, 0}, {11, 1}, {11, 2}, {11, 3}, {11, 4}, {11, 5}, {11, 6}, {11, 7}, {11, 8}, {11, 9}, {11, 10}, {11, 11}, {11, 12}, {11, 13}, {11, 14}, {11, 15}, {11, 16}, {11, 17}, {11, 18}, {11, 19} };
    pair < pair < int, int >, bool > exitOld = { { 9, 19 }, false };
    vector< pair < pair < int, int >, string > > train = { { { 5, 1 }, "engine" } };
    vector< pair < pair < int, int >, string > > food = { { { 2, 4 }, "collect" }, { { 2, 5 }, "collect" }, { { 2, 6 }, "collect" }, { { 2, 7 }, "collect" }, { { 2, 8 }, "collect" }, { { 2, 9 }, "collect" }, { { 2, 10 }, "collect" }, { { 2, 11 }, "collect" }, { { 2, 12 }, "collect" }, { { 2, 13 }, "collect" }, { { 2, 14 }, "collect" }, { { 2, 15 }, "collect" }, { { 5, 6 }, "collect" }, { { 5, 7 }, "collect" }, { { 5, 8 }, "collect" }, { { 5, 9 }, "collect" }, { { 5, 10 }, "collect" }, { { 5, 11 }, "collect" }, { { 5, 12 }, "collect" }, { { 5, 13 }, "collect" }, { { 8, 8 }, "collect" }, { { 8, 9 }, "collect" }, { { 8, 10 }, "collect" }, { { 8, 11 }, "collect" } };
    pair < int, int > board_dimentions = { 12, 20 };
    char direction = 'E';

    vector< BoardWall > border;
    int tmp = borderOld.size();
    for (int i = 0; i < tmp; i++) {
        BoardWall new_entry;
        new_entry.x = borderOld[i].second;
        new_entry.y = borderOld[i].first;
        border.push_back (new_entry);
    }

    Exit exit;
    exit.x = exitOld.first.second;
    exit.y = exitOld.first.first;
    exit.state = exitOld.second;

    long long int delta_time = 0;
    auto time = high_resolution_clock::now();
    long long int since_movement = 0;

    gfxInitDefault ();
    PrintConsole game;
    PrintConsole log;
    consoleInit (GFX_TOP, &game);
    consoleInit (GFX_BOTTOM, &log);

    while (aptMainLoop ()) {
        consoleSelect(&log);
        cout << "Deltatime: " << delta_time << endl;

        gspWaitForVBlank ();
        gfxSwapBuffers ();
        hidScanInput ();

        u32 kDown = hidKeysDown ();
        if (kDown & KEY_START) {
            break;
        }
        if (kDown & KEY_DUP) {
            direction = 'N';
        }
        if (kDown & KEY_DDOWN) {
            direction = 'S';
        }
        if (kDown & KEY_DLEFT) {
            direction = 'W';
        }
        if (kDown & KEY_DRIGHT) {
            direction = 'E';
        }

        if (since_movement >= 333 || since_movement == 0) {
            while ( since_movement >= 333 ) {
                movement (train, direction, board_dimentions);
                since_movement -= 333;
            }
        }

        collision_exit (exit, train, &log);
        collision_wall (border, train, &log);
        collision_food (food, train, &log);

        open_door (food, exit);

        consoleSelect (&game);
        consoleClear ();
        draw_border (border, game);
        draw_exit (exit, game);
        draw_train (food, game);
        draw_train (train, game);

        auto tmp_time = high_resolution_clock::now();
        auto tmp_delta_time = duration_cast<milliseconds>(tmp_time - time);
        delta_time = tmp_delta_time.count();
        since_movement += delta_time;
        time = tmp_time;
    }

    gfxExit ();
    return 0;
}