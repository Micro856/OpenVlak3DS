#include <iostream>
#include <vector>
#include <utility>
#include <chrono>

#include <3ds.h>
#include <citro2d.h>

#include "drawing.hpp"
#include "logic.hpp"
#include "lvl_file_operations.hpp"
#include "game_objects.hpp"

using namespace std;
using namespace std::chrono;

int main () {
    long long int delta_time = 0;
    auto time = high_resolution_clock::now();
    long long int since_movement = 0;

    C3D_RenderTarget* game = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    u32 bgColor = C2D_Color32 (0, 0, 0, 255);

    gfxInitDefault ();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
    PrintConsole log;
    consoleInit (GFX_BOTTOM, &log);

    Result romfs_state = romfsInit ();

    Board level;
    int level_id = 1;
    vector<string> lvl_list;
    Position last_position;

    if (romfs_state) {
        cout << "RomFS Error!" << endl;
    } else {
        lvl_list = get_levels ("romfs:/levels/vlak/list");
        level = load_level (lvl_list[level_id - 1]);
    }

    bool game_begun = false;

    while (aptMainLoop ()) {
        hidScanInput ();

        u32 kDown = hidKeysDown ();
        if (kDown & KEY_START) {
            break;
        }
        if (kDown & KEY_DLEFT) {
            if ( game_begun == false ) {
                game_begun = true;
            }
            if ( level.train[0].direction != 'E' ) {
                level.train[0].direction = 'W';
            }
        } else if (kDown & KEY_DUP) {
            if ( game_begun == false ) {
                game_begun = true;
            }
            if ( level.train[0].direction != 'S' ) {
                level.train[0].direction = 'N';
            }
        } else if (kDown & KEY_DRIGHT) {
            if ( game_begun == false ) {
                game_begun = true;
            }
            if ( level.train[0].direction != 'W') {
                level.train[0].direction = 'E';
            }
        } else if (kDown & KEY_DDOWN) {
            if ( game_begun == false ) {
                game_begun = true;
            }
            if ( level.train[0].direction != 'N') {
                level.train[0].direction = 'S';
            }
        }

        if ( game_begun == true ) {
            if ( since_movement == 0 ) {
                movement (level.train, level.width, level.height, last_position);
            } else if (since_movement >= 333 || since_movement == 0) {
                while ( since_movement >= 333 ) {
                    movement (level.train, level.width, level.height, last_position);
                    since_movement -= 333;
                }
            }

            collision_train (level.train, &log, level, level_id, lvl_list, game_begun, last_position);
            collision_wall (level.border, level.train, &log, level, level_id, lvl_list, game_begun, last_position);
            collision_food (level.food, level.train, &log, last_position);
            collision_exit (level.exit, level.train, &log, level, level_id, lvl_list, game_begun, last_position);

            open_door (level.food, level.exit);
        }

        C3D_FrameBegin (C3D_FRAME_SYNCDRAW);
        C2D_TargetClear (game, bgColor);
        C2D_SceneBegin (game);
        int tile_size;
        if ( level.width == 20 && level.height == 12 ) {
            tile_size = 20;
        } else if ( level.width == 40 && level.height == 24 ) {
            tile_size = 10;
        } else {
            tile_size = 2;
        }
        draw_border (level.border, tile_size);
        draw_exit (level.exit, tile_size);
        draw_food (level.food, tile_size);
        draw_train (level.train, tile_size);

        auto tmp_time = high_resolution_clock::now();
        if ( game_begun == true ) {
            
            auto tmp_delta_time = duration_cast<milliseconds>(tmp_time - time);
            delta_time = tmp_delta_time.count();
            since_movement += delta_time;
        }
        time = tmp_time;

        C3D_FrameEnd(0);
    }

    C2D_Fini();
	C3D_Fini();
    gfxExit ();
    return 0;
}