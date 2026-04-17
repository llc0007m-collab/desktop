#pragma once
#include <windows.h>
#include <memory>
#include "Storage.h"
#include "DesktopWindow.h"
#include "Watcher.h"

namespace dio {

class App {
public:
    explicit App(HINSTANCE hInst);
    ~App();

    bool Init();
    int  Run(int nCmdShow);

private:
    void SeedDefaults();
    void Rescan();

    HINSTANCE                      m_hInst = nullptr;
    std::unique_ptr<DesktopWindow> m_window;
    Layout                         m_layout;
    Watcher                        m_userWatcher;
    Watcher                        m_publicWatcher;
};

} // namespace dio
