#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>
#include <citro2d.h>

#include "drawing.hpp"
#include "game_objects.hpp"

#define TILE 20

using namespace std;

void draw_border (vector< BoardWall > vector) {
    u32 WallColor = C2D_Color32 (255, 0, 0, 255);
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x * TILE;
        int y = vector[i].y * TILE;
        C2D_DrawRectSolid (x, y, 0, TILE, TILE, WallColor);
    }
}

void draw_exit (Exit exit) {
    u32 ExitClosedColor = C2D_Color32 (255, 255, 0, 255);
    u32 ExitOpenColor = C2D_Color32 (255, 255, 255, 255);
    int x = exit.x * TILE;
    int y = exit.y * TILE;
    if ( exit.state == 0 ) {
        C2D_DrawRectSolid (x, y, 0, TILE, TILE, ExitClosedColor);
    } else {
        C2D_DrawRectSolid (x, y, 0, TILE, TILE, ExitOpenColor);
    }
}

void draw_train (vector< PlayerObject > vector) {
    u32 TrainColor = C2D_Color32 (0, 0, 255, 255);
    u32 FoodColor = C2D_Color32 (255, 255, 255, 255);
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x * TILE;
        int y = vector[i].y * TILE;
        if ( vector[i].type == "engine" ) {
            C2D_DrawRectSolid (x, y, 0, TILE, TILE, TrainColor);
        // } else if ( vector[i].type == "collect" ) {
        //     C2D_DrawRectSolid (x, y, 0, TILE, TILE, FoodColor);
        // }
        } else {
            C2D_DrawRectSolid (x, y, 0, TILE, TILE, FoodColor);
        }
    }
}

void draw_food (vector< FoodObject > vector) {
    u32 TrainColor = C2D_Color32 (0, 0, 255, 255);
    u32 FoodColor = C2D_Color32 (0, 255, 0, 255);
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].x * TILE;
        int y = vector[i].y * TILE;
        C2D_DrawRectSolid (x, y, 0, TILE, TILE, FoodColor);
        // if ( vector[i].type == "engine" ) {
        //     C2D_DrawRectSolid (x, y, 0, TILE, TILE, TrainColor);
        // } else if ( vector[i].type == "collect" ) {
        //     C2D_DrawRectSolid (x, y, 0, TILE, TILE, FoodColor);
        // }
    }
}