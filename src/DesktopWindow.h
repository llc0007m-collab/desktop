#pragma once
#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <functional>
#include "Types.h"
#include "Layout.h"
#include "IconCache.h"
#include "Storage.h"

namespace dio {

class DesktopWindow {
public:
    DesktopWindow(HINSTANCE hInst, Layout* layout);
    ~DesktopWindow();

    bool Create();
    void Show(int nCmdShow);
    HWND Hwnd() const { return m_hwnd; }

    void SetRescanHandler(std::function<void()> fn) { m_onRescan = std::move(fn); }
    void Invalidate();

private:
    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp);

    bool AttachToWorkerW();
    bool CreateRenderTarget();
    void OnPaint();
    void OnResize(UINT w, UINT h);
    void OnLButtonDown(float x, float y);
    void OnMouseMove(float x, float y);
    void OnLButtonUp(float x, float y);
    void OnLButtonDblClk(float x, float y);
    void RecomputeFrame();

    HINSTANCE m_hInst = nullptr;
    HWND      m_hwnd = nullptr;
    HWND      m_workerW = nullptr;

    Microsoft::WRL::ComPtr<ID2D1Factory>          m_d2d;
    Microsoft::WRL::ComPtr<ID2D1HwndRenderTarget> m_rt;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush>  m_brushTitle;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush>  m_brushBody;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush>  m_brushText;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush>  m_brushHover;
    Microsoft::WRL::ComPtr<IDWriteFactory>        m_dwrite;
    Microsoft::WRL::ComPtr<IDWriteTextFormat>     m_textFormat;

    Layout*      m_layout = nullptr;
    IconCache    m_iconCache;
    FrameLayout  m_frame;

    int   m_dragIcon = -1;
    POINT m_dragPos{};

    std::function<void()> m_onRescan;
};

} // namespace dio
