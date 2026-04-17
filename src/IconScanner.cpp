#include "IconScanner.h"
#include <shlobj.h>

namespace dio {

static std::filesystem::path KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR p = nullptr;
    std::filesystem::path out;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p))) {
        out = p;
        CoTaskMemFree(p);
    }
    return out;
}

std::filesystem::path UserDesktopPath()   { return KnownFolder(FOLDERID_Desktop); }
std::filesystem::path PublicDesktopPath() { return KnownFolder(FOLDERID_PublicDesktop); }

static void ScanDir(const std::filesystem::path& dir, std::vector<IconItem>& out) {
    std::error_code ec;
    if (!std::filesystem::exists(dir, ec)) return;
    for (auto& entry : std::filesystem::directory_iterator(dir, ec)) {
        if (!entry.is_regular_file(ec)) continue;
        IconItem it;
        it.path = entry.path().wstring();
        it.name = entry.path().stem().wstring();
        out.push_back(std::move(it));
    }
}

std::vector<IconItem> ScanDesktopShortcuts() {
    std::vector<IconItem> items;
    ScanDir(UserDesktopPath(), items);
    ScanDir(PublicDesktopPath(), items);
    return items;
}

} // namespace dio
