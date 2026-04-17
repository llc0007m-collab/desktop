#include "Storage.h"
#include <shlobj.h>
#include <fstream>

namespace dio {

std::filesystem::path DefaultLayoutPath() {
    PWSTR p = nullptr;
    std::filesystem::path out;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &p))) {
        out = std::filesystem::path(p) / L"DesktopIconOverlay";
        CoTaskMemFree(p);
        std::error_code ec;
        std::filesystem::create_directories(out, ec);
        out /= L"layout.json";
    }
    return out;
}

bool LoadLayout(const std::filesystem::path& p, Layout& out) {
    (void)out;
    std::ifstream f(p);
    if (!f) return false;
    // TODO(week 4): integrate nlohmann/json and populate Layout.
    return true;
}

bool SaveLayout(const std::filesystem::path& p, const Layout& in) {
    (void)in;
    std::ofstream f(p, std::ios::trunc);
    if (!f) return false;
    // TODO(week 4): serialize Layout via nlohmann/json.
    f << "{\n  \"version\": 1\n}\n";
    return true;
}

} // namespace dio
