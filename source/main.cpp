#include <iostream>
#include <3ds.h>
using namespace std;

int main () {

    gfxInitDefault ();
    consoleInit (GFX_TOP, NULL);

    cout << "Hello, world!" << endl;

    while (aptMainLoop ()) {
        gspWaitForVBlank ();
        gfxSwapBuffers ();
        hidScanInput ();

        u32 kDown = hidKeysDown ();
        if (kDown & KEY_START) {
            break;
        }
    }

    gfxExit ();
    return 0;
}