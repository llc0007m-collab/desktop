#include "DesktopShell.h"
#include <windows.h>
#include <shlobj.h>

namespace dio {

static void SetHidden(bool hidden) {
    SHELLSTATE s{};
    s.fHideIcons = hidden ? 1 : 0;
    SHGetSetSettings(&s, SSF_HIDEICONS, TRUE);
    // Ask Explorer to refresh its shell state.
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
        reinterpret_cast<LPARAM>(L"ShellState"),
        SMTO_ABORTIFHUNG, 200, nullptr);
}

void HideNativeIcons() { SetHidden(true); }
void ShowNativeIcons() { SetHidden(false); }

} // namespace dio
