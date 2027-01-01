#include <iostream>
#include <vector>
#include <utility>
#include <chrono>

#include <3ds.h>
#include <citro2d.h>

#include "drawing.hpp"
#include "logic.hpp"
#include "game_objects.hpp"

using namespace std;
using namespace std::chrono;

int main () {
    vector< pair < int, int > > borderOld = { {0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}, {0, 8}, {0, 9}, {0, 10}, {0, 11}, {0, 12}, {0, 13}, {0, 14}, {0, 15}, {0, 16}, {0, 17}, {0, 18}, {0, 19}, {1, 0}, {1, 19}, {2, 0}, {2, 19}, {3, 0}, {3, 19}, {4, 0}, {4, 19}, {5, 0}, {5, 19}, {6, 0}, {6, 19}, {7, 0}, {7, 19}, {8, 0}, {8, 19}, {9, 0}, {10, 0}, {10, 19}, {11, 0}, {11, 1}, {11, 2}, {11, 3}, {11, 4}, {11, 5}, {11, 6}, {11, 7}, {11, 8}, {11, 9}, {11, 10}, {11, 11}, {11, 12}, {11, 13}, {11, 14}, {11, 15}, {11, 16}, {11, 17}, {11, 18}, {11, 19} };
    vector< pair < pair < int, int >, string > > foodOld = { { { 2, 4 }, "collect" }, { { 2, 5 }, "engine" }, { { 2, 6 }, "collect" }, { { 2, 7 }, "engine" }, { { 2, 8 }, "collect" }, { { 2, 9 }, "collect" }, { { 2, 10 }, "collect" }, { { 2, 11 }, "collect" }, { { 2, 12 }, "collect" }, { { 2, 13 }, "collect" }, { { 2, 14 }, "collect" }, { { 2, 15 }, "collect" }, { { 5, 6 }, "collect" }, { { 5, 7 }, "collect" }, { { 5, 8 }, "collect" }, { { 5, 9 }, "collect" }, { { 5, 10 }, "collect" }, { { 5, 11 }, "collect" }, { { 5, 12 }, "collect" }, { { 5, 13 }, "collect" }, { { 8, 8 }, "collect" }, { { 8, 9 }, "collect" }, { { 8, 10 }, "collect" }, { { 8, 11 }, "collect" } };
    BoardWall board_dimentions; 
    board_dimentions.x = 20;
    board_dimentions.y = 12;

    vector< BoardWall > border;
    {
        int tmp = borderOld.size();
        for (int i = 0; i < tmp; i++) {
            BoardWall new_entry;
            new_entry.x = borderOld[i].second;
            new_entry.y = borderOld[i].first;
            border.push_back (new_entry);
        }
    }
    Exit exit;
    exit.x = 19;
    exit.y = 9;
    exit.state = false;
    vector< PlayerObject > train;
    {
        PlayerObject new_entry;
        new_entry.x = 1;
        new_entry.y = 5;
        new_entry.direction = 'E';
        new_entry.type = "engine";
        train.push_back (new_entry);
    }

    vector< FoodObject > food;
    {
        int tmp = foodOld.size();
        for (int i = 0; i < tmp; i++) {
            FoodObject new_entry;
            new_entry.x = foodOld[i].first.second;
            new_entry.y = foodOld[i].first.first;
            new_entry.type = foodOld[i].second;
            food.push_back (new_entry);
        }
    }

    long long int delta_time = 0;
    auto time = high_resolution_clock::now();
    long long int since_movement = 0;

    gfxInitDefault ();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
    PrintConsole log;
    consoleInit (GFX_BOTTOM, &log);

    C3D_RenderTarget* game = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    u32 bgColor = C2D_Color32 (0, 0, 0, 255);

    while (aptMainLoop ()) {
        hidScanInput ();

        u32 kDown = hidKeysDown ();
        if (kDown & KEY_START) {
            break;
        }
        if (kDown & KEY_DUP) {
            train[0].direction = 'N';
        }
        if (kDown & KEY_DDOWN) {
            train[0].direction = 'S';
        }
        if (kDown & KEY_DLEFT) {
            train[0].direction = 'W';
        }
        if (kDown & KEY_DRIGHT) {
            train[0].direction = 'E';
        }

        if (since_movement >= 333 || since_movement == 0) {
            while ( since_movement >= 333 ) {
                movement (train, board_dimentions);
                since_movement -= 333;
            }
        }

        collision_train (train, &log);
        collision_exit (exit, train, &log);
        collision_wall (border, train, &log);
        collision_food (food, train, &log);

        open_door (food, exit);

        C3D_FrameBegin (C3D_FRAME_SYNCDRAW);
        C2D_TargetClear (game, bgColor);
        C2D_SceneBegin (game);
        draw_border (border);
        draw_exit (exit);
        draw_food (food);
        draw_train (train);

        auto tmp_time = high_resolution_clock::now();
        auto tmp_delta_time = duration_cast<milliseconds>(tmp_time - time);
        delta_time = tmp_delta_time.count();
        since_movement += delta_time;
        time = tmp_time;

        C3D_FrameEnd(0);
    }

    C2D_Fini();
	C3D_Fini();
    gfxExit ();
    return 0;
}