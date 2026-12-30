#include <iostream>
#include <vector>
#include <utility>

#include <3ds.h>
using namespace std;

void draw_border (vector< pair < int, int > > vector, PrintConsole& console) {
    int size = vector.size();
    for (int i = 0; i < size; i++) {
        int x = vector[i].first;
        int y = vector[i].second;
        console.cursorX = x + 2;
        console.cursorY = y + 2;
        cout << "#";
    }
}

int main () {
    vector< pair < int, int > > border = { {0, 0}, {1, 1}, {2, 2} };

    gfxInitDefault ();
    PrintConsole game;
    consoleInit (GFX_TOP, &game);

    while (aptMainLoop ()) {
        gspWaitForVBlank ();
        gfxSwapBuffers ();
        hidScanInput ();

        draw_border (border, game);

        u32 kDown = hidKeysDown ();
        if (kDown & KEY_START) {
            break;
        }
    }

    gfxExit ();
    return 0;
}