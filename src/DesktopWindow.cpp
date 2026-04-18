#include "DesktopWindow.h"
#include <windowsx.h>
#include <shellapi.h>

// Win32's DrawText macro clashes with ID2D1RenderTarget::DrawText.
// We avoid the conflict entirely by using DrawTextLayout below.
#ifdef DrawText
#undef DrawText
#endif

namespace dio {

static constexpr wchar_t kClassName[]   = L"DioDesktopOverlay";
static constexpr UINT    kSpawnWorkerW  = 0x052C;
static constexpr COLORREF kColorKey     = RGB(255, 0, 255); // magenta

static HWND g_foundWorkerW = nullptr;

static BOOL CALLBACK EnumFindWorkerW(HWND top, LPARAM) {
    HWND shell = FindWindowExW(top, nullptr, L"SHELLDLL_DefView", nullptr);
    if (shell) {
        g_foundWorkerW = FindWindowExW(nullptr, top, L"WorkerW", nullptr);
    }
    return TRUE;
}

DesktopWindow::DesktopWindow(HINSTANCE hInst, Layout* layout)
    : m_hInst(hInst), m_layout(layout) {}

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
    RECT rc; GetClientRect(m_hwnd, &rc);
    auto size = D2D1::SizeU(
        static_cast<UINT32>(rc.right - rc.left),
        static_cast<UINT32>(rc.bottom - rc.top));

    HRESULT hr = m_d2d->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(m_hwnd, size),
        m_rt.ReleaseAndGetAddressOf());
    if (FAILED(hr)) return false;

    m_rt->CreateSolidColorBrush(
        D2D1::ColorF(0.16f, 0.16f, 0.22f, 1.0f),
        m_brushTitle.ReleaseAndGetAddressOf());
    m_rt->CreateSolidColorBrush(
        D2D1::ColorF(0.10f, 0.10f, 0.14f, 1.0f),
        m_brushBody.ReleaseAndGetAddressOf());
    m_rt->CreateSolidColorBrush(
        D2D1::ColorF(0.95f, 0.95f, 0.98f, 1.0f),
        m_brushText.ReleaseAndGetAddressOf());
    m_rt->CreateSolidColorBrush(
        D2D1::ColorF(0.25f, 0.55f, 0.95f, 0.45f),
        m_brushHover.ReleaseAndGetAddressOf());

    m_iconCache.Reset();
    m_iconCache.Init(m_rt.Get());
    return true;
}

bool DesktopWindow::Create() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 m_d2d.GetAddressOf()))) return false;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
            __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(m_dwrite.GetAddressOf())))) return false;
    m_dwrite->CreateTextFormat(L"Segoe UI", nullptr,
        DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"",
        m_textFormat.GetAddressOf());
    if (m_textFormat) {
        m_textFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        m_textFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }

    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_DBLCLKS;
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
        WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kClassName, L"DIO",
        WS_CHILD | WS_VISIBLE,
        x, y, w, h,
        m_workerW, nullptr, m_hInst, this);
    if (!m_hwnd) return false;

    // Color-key magenta pixels to transparent so wallpaper shows through.
    SetLayeredWindowAttributes(m_hwnd, kColorKey, 255, LWA_COLORKEY);

    return CreateRenderTarget();
}

void DesktopWindow::Show(int nCmdShow) {
    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);
}

void DesktopWindow::Invalidate() {
    if (m_hwnd) InvalidateRect(m_hwnd, nullptr, FALSE);
}

void DesktopWindow::RecomputeFrame() {
    if (!m_layout) return;
    RECT rc; GetClientRect(m_hwnd, &rc);
    D2D1_SIZE_F canvas = D2D1::SizeF(
        static_cast<float>(rc.right - rc.left),
        static_cast<float>(rc.bottom - rc.top));
    m_frame = ComputeFrame(m_layout->groups, m_layout->icons, canvas);
}

LRESULT CALLBACK DesktopWindow::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    DesktopWindow* self = nullptr;
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        self = static_cast<DesktopWindow*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(self));
        if (self) self->m_hwnd = hwnd;
    } else {
        self = reinterpret_cast<DesktopWindow*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA));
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
    case WM_LBUTTONDOWN:
        OnLButtonDown(static_cast<float>(GET_X_LPARAM(lp)),
                      static_cast<float>(GET_Y_LPARAM(lp)));
        return 0;
    case WM_MOUSEMOVE:
        OnMouseMove(static_cast<float>(GET_X_LPARAM(lp)),
                    static_cast<float>(GET_Y_LPARAM(lp)));
        return 0;
    case WM_LBUTTONUP:
        OnLButtonUp(static_cast<float>(GET_X_LPARAM(lp)),
                    static_cast<float>(GET_Y_LPARAM(lp)));
        return 0;
    case WM_LBUTTONDBLCLK:
        OnLButtonDblClk(static_cast<float>(GET_X_LPARAM(lp)),
                        static_cast<float>(GET_Y_LPARAM(lp)));
        return 0;
    case WM_DIO_RESCAN:
        if (m_onRescan) m_onRescan();
        RecomputeFrame();
        Invalidate();
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(m_hwnd, msg, wp, lp);
}

void DesktopWindow::OnResize(UINT w, UINT h) {
    if (m_rt) m_rt->Resize(D2D1::SizeU(w, h));
    RecomputeFrame();
}

void DesktopWindow::OnPaint() {
    if (!m_rt || !m_layout) { ValidateRect(m_hwnd, nullptr); return; }
    if (m_frame.groups.empty()) RecomputeFrame();

    m_rt->BeginDraw();
    // Clear to the color key so the wallpaper shows through outside of panels.
    m_rt->Clear(D2D1::ColorF(1.0f, 0.0f, 1.0f, 1.0f));

    for (const auto& lg : m_frame.groups) {
        const auto& g = m_layout->groups[lg.groupIndex];

        D2D1_ROUNDED_RECT titleRR{ lg.titleBar, 8.0f, 8.0f };
        m_rt->FillRoundedRectangle(titleRR, m_brushTitle.Get());

        if (!g.collapsed) {
            D2D1_ROUNDED_RECT bodyRR{ lg.body, 8.0f, 8.0f };
            m_rt->FillRoundedRectangle(bodyRR, m_brushBody.Get());
        }

        if (m_textFormat && m_dwrite) {
            D2D1_RECT_F t = lg.titleBar;
            t.left += 12.0f;
            Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
            HRESULT hr = m_dwrite->CreateTextLayout(
                g.title.c_str(),
                static_cast<UINT32>(g.title.size()),
                m_textFormat.Get(),
                t.right - t.left,
                t.bottom - t.top,
                layout.GetAddressOf());
            if (SUCCEEDED(hr) && layout) {
                m_rt->DrawTextLayout(
                    D2D1::Point2F(t.left, t.top),
                    layout.Get(),
                    m_brushText.Get());
            }
        }

        for (const auto& ip : lg.icons) {
            if (static_cast<int>(ip.iconIndex) == m_dragIcon) continue;
            const auto& icon = m_layout->icons[ip.iconIndex];
            ID2D1Bitmap* bmp = m_iconCache.GetOrLoad(icon.path, 48);
            if (bmp) m_rt->DrawBitmap(bmp, ip.rect);
        }
    }

    // Drag ghost on top.
    if (m_dragIcon >= 0 && m_dragIcon < static_cast<int>(m_layout->icons.size())) {
        const auto& icon = m_layout->icons[m_dragIcon];
        ID2D1Bitmap* bmp = m_iconCache.GetOrLoad(icon.path, 48);
        if (bmp) {
            D2D1_RECT_F r = D2D1::RectF(
                static_cast<float>(m_dragPos.x) - 24.0f,
                static_cast<float>(m_dragPos.y) - 24.0f,
                static_cast<float>(m_dragPos.x) + 24.0f,
                static_cast<float>(m_dragPos.y) + 24.0f);
            m_rt->DrawBitmap(bmp, r, 0.8f);
        }
    }

    HRESULT hr = m_rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        m_rt.Reset();
        CreateRenderTarget();
    }
    ValidateRect(m_hwnd, nullptr);
}

void DesktopWindow::OnLButtonDown(float x, float y) {
    int idx = HitTestIcon(m_frame, x, y);
    if (idx < 0) return;
    m_dragIcon = idx;
    m_dragPos = { static_cast<LONG>(x), static_cast<LONG>(y) };
    SetCapture(m_hwnd);
}

void DesktopWindow::OnMouseMove(float x, float y) {
    if (m_dragIcon < 0) return;
    m_dragPos = { static_cast<LONG>(x), static_cast<LONG>(y) };
    Invalidate();
}

void DesktopWindow::OnLButtonUp(float x, float y) {
    if (m_dragIcon < 0) return;
    ReleaseCapture();

    int gi = HitTestGroup(m_frame, x, y);
    if (gi >= 0 && m_layout &&
        m_dragIcon < static_cast<int>(m_layout->icons.size())) {
        auto& icon = m_layout->icons[m_dragIcon];
        icon.groupId = m_layout->groups[gi].id;
        icon.pinned  = true;
        icon.pos     = { static_cast<LONG>(x), static_cast<LONG>(y) };
        RecomputeFrame();
    }
    m_dragIcon = -1;
    Invalidate();
}

void DesktopWindow::OnLButtonDblClk(float x, float y) {
    int idx = HitTestIcon(m_frame, x, y);
    if (idx < 0 || !m_layout) return;
    const auto& it = m_layout->icons[idx];
    ShellExecuteW(nullptr, L"open", it.path.c_str(),
        nullptr, nullptr, SW_SHOWNORMAL);
}

} // namespace dio
