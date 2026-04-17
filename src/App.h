#pragma once
#include <windows.h>
#include <memory>
#include "DesktopWindow.h"
#include "Storage.h"

namespace dio {

class App {
public:
    explicit App(HINSTANCE hInst);
    ~App();

    bool Init();
    int  Run(int nCmdShow);

private:
    HINSTANCE                       m_hInst = nullptr;
    std::unique_ptr<DesktopWindow>  m_window;
    Layout                          m_layout;
};

} // namespace dio
