#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>

#include "drawing.hpp"
#include "logic.hpp"

using namespace std;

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