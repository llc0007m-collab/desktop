#pragma once
#include <windows.h>
#include <string>
#include <vector>

namespace dio {

// Custom window messages
constexpr UINT WM_DIO_RESCAN = WM_APP + 1;

struct IconItem {
    std::wstring path;
    std::wstring target;
    std::wstring name;
    std::string  groupId;
    bool         pinned = false;
    POINT        pos{0, 0};
};

struct Rule {
    std::string id;
    std::string groupId;
    std::vector<std::wstring> extMatches;     // e.g. L".exe", L".lnk"
    std::vector<std::wstring> pathContains;   // substring match on full path
};

struct Group {
    std::string  id;
    std::wstring title;
    bool         collapsed = false;
    RECT         frame{0, 0, 240, 320};
    int          order = 0;
};

} // namespace dio
