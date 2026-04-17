#include "App.h"
#include "DesktopShell.h"
#include "IconScanner.h"
#include "RuleEngine.h"
#include "Types.h"
#include <objbase.h>
#include <algorithm>

namespace dio {

App::App(HINSTANCE hInst) : m_hInst(hInst) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
}

App::~App() {
    ShowNativeIcons();
    CoUninitialize();
}

void App::SeedDefaults() {
    if (!m_layout.groups.empty()) return;
    auto addGroup = [&](const char* id, const wchar_t* title, int order){
        Group g; g.id = id; g.title = title; g.order = order;
        m_layout.groups.push_back(std::move(g));
    };
    addGroup("browsers", L"Browsers", 0);
    addGroup("dev",      L"Dev",      1);
    addGroup("docs",     L"Docs",     2);
    addGroup("apps",     L"Apps",     3);
    addGroup("misc",     L"Misc",     4);

    auto addRule = [&](const char* id, const char* grp,
                       std::vector<std::wstring> exts,
                       std::vector<std::wstring> contains){
        Rule r; r.id = id; r.groupId = grp;
        r.extMatches = std::move(exts);
        r.pathContains = std::move(contains);
        m_layout.rules.push_back(std::move(r));
    };
    addRule("r-browsers", "browsers", {},
        {L"Chrome", L"Firefox", L"Edge", L"Brave"});
    addRule("r-dev",      "dev",      {L".cpp", L".py", L".js", L".ts"},
        {L"Code", L"VisualStudio", L"WindowsTerminal", L"IntelliJ"});
    addRule("r-docs",     "docs",     {L".pdf", L".docx", L".txt", L".md"}, {});
    addRule("r-apps",     "apps",     {L".lnk", L".exe"}, {});
}

bool App::Init() {
    LoadLayout(DefaultLayoutPath(), m_layout);
    SeedDefaults();

    HideNativeIcons();

    m_window = std::make_unique<DesktopWindow>(m_hInst, &m_layout);
    if (!m_window->Create()) return false;

    m_window->SetRescanHandler([this]{ Rescan(); });

    Rescan();

    HWND target = m_window->Hwnd();
    auto postRescan = [target]{
        if (target) PostMessageW(target, WM_DIO_RESCAN, 0, 0);
    };
    m_userWatcher.Start(UserDesktopPath(), postRescan);
    m_publicWatcher.Start(PublicDesktopPath(), postRescan);

    return true;
}

void App::Rescan() {
    auto fresh = ScanDesktopShortcuts();

    // Preserve user-assigned groupId/pinned/pos for shortcuts that still exist.
    for (auto& cur : fresh) {
        auto it = std::find_if(m_layout.icons.begin(), m_layout.icons.end(),
            [&](const IconItem& o){ return o.path == cur.path; });
        if (it != m_layout.icons.end()) {
            cur.groupId = it->groupId;
            cur.pinned  = it->pinned;
            cur.pos     = it->pos;
        }
    }

    m_layout.icons = std::move(fresh);
    ApplyRules(m_layout.icons, m_layout.rules);
}

int App::Run(int nCmdShow) {
    m_window->Show(nCmdShow);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    m_userWatcher.Stop();
    m_publicWatcher.Stop();
    SaveLayout(DefaultLayoutPath(), m_layout);
    return static_cast<int>(msg.wParam);
}

} // namespace dio
