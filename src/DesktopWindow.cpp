#include "DesktopWindow.h"

namespace dio {

static constexpr wchar_t kClassName[] = L"DioDesktopOverlay";

// Progman message that forces spawn of the WorkerW behind the icon layer.
// Documented reverse-engineering trick; stable since Win7.
static constexpr UINT kSpawnWorkerW = 0x052C;

static HWND g_foundWorkerW = nullptr;

static BOOL CALLBACK EnumFindWorkerW(HWND top, LPARAM) {
    HWND shell = FindWindowExW(top, nullptr, L"SHELLDLL_DefView", nullptr);
    if (shell) {
        g_foundWorkerW = FindWindowExW(nullptr, top, L"WorkerW", nullptr);
    }
    return TRUE;
}

DesktopWindow::DesktopWindow(HINSTANCE hInst) : m_hInst(hInst) {}

DesktopWindow::~DesktopWindow() {
    if (m_hwnd) DestroyWindow(m_hwnd);
}

bool DesktopWindow::AttachToWorkerW() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) return false;
    SendMessageTimeoutW(progman, kSpawnWorkerW, 0, 0, SMTO_NORMAL, 1000, nullptr);
    g_foundWorkerW = nullptr;
    EnumWindows(EnumFindWorkerW, 0);
    m_workerW = g_foundWorkerW;
    return m_workerW != nullptr;
}

bool DesktopWindow::CreateRenderTarget() {
    RECT rc;
    GetClientRect(m_hwnd, &rc);
    const auto size = D2D1::SizeU(
        static_cast<UINT32>(rc.right - rc.left),
        static_cast<UINT32>(rc.bottom - rc.top));

    return SUCCEEDED(m_d2d->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(m_hwnd, size),
        m_rt.ReleaseAndGetAddressOf()));
}

bool DesktopWindow::Create() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 m_d2d.GetAddressOf()))) {
        return false;
    }

    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = &DesktopWindow::WndProc;
    wc.hInstance     = m_hInst;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    RegisterClassExW(&wc);

    if (!AttachToWorkerW()) return false;

    const int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int h = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    m_hwnd = CreateWindowExW(
        WS_EX_NOACTIVATE,
        kClassName, L"DIO",
        WS_CHILD | WS_VISIBLE,
        x, y, w, h,
        m_workerW, nullptr, m_hInst, this);
    if (!m_hwnd) return false;

    return CreateRenderTarget();
}

void DesktopWindow::Show(int nCmdShow) {
    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);
}

LRESULT CALLBACK DesktopWindow::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    DesktopWindow* self = nullptr;
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        self = static_cast<DesktopWindow*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        if (self) self->m_hwnd = hwnd;
    } else {
        self = reinterpret_cast<DesktopWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }
    if (self) return self->HandleMessage(msg, wp, lp);
    return DefWindowProcW(hwnd, msg, wp, lp);
}

LRESULT DesktopWindow::HandleMessage(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT:
        OnPaint();
        return 0;
    case WM_SIZE:
        OnResize(LOWORD(lp), HIWORD(lp));
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(m_hwnd, msg, wp, lp);
}

void DesktopWindow::OnResize(UINT w, UINT h) {
    if (m_rt) m_rt->Resize(D2D1::SizeU(w, h));
}

void DesktopWindow::OnPaint() {
    if (!m_rt) return;
    m_rt->BeginDraw();
    m_rt->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
    // Week 1 scaffold: render a single diagnostic marker so you can confirm
    // the overlay is attached to WorkerW. Real group/icon rendering: week 3.
    D2D1_RECT_F marker = D2D1::RectF(24.0f, 24.0f, 240.0f, 72.0f);
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    if (SUCCEEDED(m_rt->CreateSolidColorBrush(
            D2D1::ColorF(0.1f, 0.6f, 1.0f, 0.75f), brush.GetAddressOf()))) {
        m_rt->FillRectangle(marker, brush.Get());
    }
    HRESULT hr = m_rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        m_rt.Reset();
        CreateRenderTarget();
    }
    ValidateRect(m_hwnd, nullptr);
}

} // namespace dio
