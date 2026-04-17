#include "App.h"
#include <objbase.h>

namespace dio {

App::App(HINSTANCE hInst) : m_hInst(hInst) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
}

App::~App() {
    CoUninitialize();
}

bool App::Init() {
    LoadLayout(DefaultLayoutPath(), m_layout);
    m_window = std::make_unique<DesktopWindow>(m_hInst);
    return m_window->Create();
}

int App::Run(int nCmdShow) {
    m_window->Show(nCmdShow);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    SaveLayout(DefaultLayoutPath(), m_layout);
    return static_cast<int>(msg.wParam);
}

} // namespace dio
