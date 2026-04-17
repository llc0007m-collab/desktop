#include "App.h"

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int nCmdShow) {
    dio::App app(hInst);
    if (!app.Init()) return 1;
    return app.Run(nCmdShow);
}
