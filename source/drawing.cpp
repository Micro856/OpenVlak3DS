#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>
#include <citro2d.h>

#include "drawing.hpp"
#include "game_objects.hpp"

using namespace std;

void draw_border (vector< BoardWall > vector, int tile_size) {
    u32 WallColor = C2D_Color32 (255, 0, 0, 255);
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x * tile_size;
        int y = vector[i].y * tile_size;
        C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, WallColor);
    }
}

void draw_exit (Exit exit, int tile_size) {
    u32 ExitClosedColor = C2D_Color32 (255, 255, 0, 255);
    u32 ExitOpenColor = C2D_Color32 (255, 255, 255, 255);
    int x = exit.x * tile_size;
    int y = exit.y * tile_size;
    if ( exit.state == 0 ) {
        C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, ExitClosedColor);
    } else {
        C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, ExitOpenColor);
    }
}

void draw_train (vector< PlayerObject > vector, int tile_size) {
    u32 TrainColor = C2D_Color32 (0, 0, 255, 255);
    u32 FoodColor = C2D_Color32 (255, 255, 255, 255);
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x * tile_size;
        int y = vector[i].y * tile_size;
        if ( vector[i].type == "engine" ) {
            C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, TrainColor);
        // } else if ( vector[i].type == "collect" ) {
        //     C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, FoodColor);
        // }
        } else {
            C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, FoodColor);
        }
    }
}

void draw_food (vector< FoodObject > vector, int tile_size) {
    u32 TrainColor = C2D_Color32 (0, 0, 255, 255);
    u32 FoodColor = C2D_Color32 (0, 255, 0, 255);
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x * tile_size;
        int y = vector[i].y * tile_size;
        C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, FoodColor);
        // if ( vector[i].type == "engine" ) {
        //     C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, TrainColor);
        // } else if ( vector[i].type == "collect" ) {
        //     C2D_DrawRectSolid (x, y, 0, tile_size, tile_size, FoodColor);
        // }
    }
}