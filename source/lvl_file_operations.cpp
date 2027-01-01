#include <iostream>
#include <vector>
#include <string>
#include <fstream>

#include <3ds.h>

#include "lvl_file_operations.hpp"
#include "game_objects.hpp"

vector<string> get_levels (string path) {
    vector<string> vector;
    ifstream file(path);
    int amount;
    file >> amount;
    for (int i = 0; i < amount; i++) {
        string level_path;
        file >> level_path;
        vector.push_back(level_path);
    }
    file.close ();
    return vector;
}

Board load_level (string path) {
    Board level;
    vector<BoardWall> wall;
    Exit exit;
    vector<FoodObject> food;
    vector<PlayerObject> train;

    ifstream config_file(path);
    int height;
    int width;
    string layout_path;
    config_file >> height;
    config_file >> width;
    config_file >> layout_path;
    ifstream layout_file(layout_path);
    config_file.close ();
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            char object;
            layout_file >> object;
            if (object == '#') {
                BoardWall new_entry;
                new_entry.x = j;
                new_entry.y = i;
                wall.push_back (new_entry);
            } else if (object == 'E') {
                exit.x = j;
                exit.y = i;
                exit.state = false;
            } else if (object == '*') {
                PlayerObject new_entry;
                new_entry.x = j;
                new_entry.y = i;
                new_entry.direction = 'E';
                new_entry.type = "engine";
                train.push_back (new_entry);
            } else if (object != '.') {
                FoodObject new_entry;
                new_entry.x = j;
                new_entry.y = i;
                if ( object == '@') {
                    new_entry.type = "diamond";
                } else if (object == '^') {
                    new_entry.type = "crown";
                } else if (object == 'T') {
                    new_entry.type = "tree";
                } else if (object == 'A') {
                    new_entry.type = "apple";
                } else if (object == 'C') {
                    new_entry.type = "cow";
                } else if (object == '8') {
                    new_entry.type = "cherry";
                } else if (object == 'F') {
                    new_entry.type = "fish";
                } else if (object == 'G') {
                    new_entry.type = "giraffe";
                } else if (object == 'I') {
                    new_entry.type = "ice";
                } else if (object == 'B') {
                    new_entry.type = "birthday";
                }  else if (object == 'D') {
                    new_entry.type = "device";
                } else if (object == 'M') {
                    new_entry.type = "machine";
                } else if (object == '9') {
                    new_entry.type = "balloon";
                } else if (object == 'O') {
                    new_entry.type = "clock";
                } else if (object == '+') {
                    new_entry.type = "elephant";
                } else if (object == 'W') {
                    new_entry.type = "wine";
                }  else if (object == '$') {
                    new_entry.type = "money";
                } else if (object == '&') {
                    new_entry.type = "airplane";
                }
                food.push_back (new_entry);
            }
        }
    }

    layout_file.close ();

    level.border = wall;
    level.exit = exit;
    level.food = food;
    level.train = train;
    level.height = height;
    level.width = width;

    return level;
}