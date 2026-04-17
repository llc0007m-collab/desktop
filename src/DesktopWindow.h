#pragma once
#include <windows.h>
#include <d2d1.h>
#include <wrl/client.h>

namespace dio {

class DesktopWindow {
public:
    explicit DesktopWindow(HINSTANCE hInst);
    ~DesktopWindow();

    bool Create();
    void Show(int nCmdShow);
    HWND Hwnd() const { return m_hwnd; }

private:
    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp);

    bool AttachToWorkerW();
    bool CreateRenderTarget();
    void OnPaint();
    void OnResize(UINT w, UINT h);

    HINSTANCE m_hInst = nullptr;
    HWND      m_hwnd  = nullptr;
    HWND      m_workerW = nullptr;
    Microsoft::WRL::ComPtr<ID2D1Factory>          m_d2d;
    Microsoft::WRL::ComPtr<ID2D1HwndRenderTarget> m_rt;
};

} // namespace dio
