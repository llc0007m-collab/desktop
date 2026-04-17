#include "RuleEngine.h"
#include <algorithm>
#include <cwctype>

namespace dio {

static bool IEndsWith(const std::wstring& s, const std::wstring& suffix) {
    if (s.size() < suffix.size()) return false;
    return std::equal(suffix.rbegin(), suffix.rend(), s.rbegin(),
        [](wchar_t a, wchar_t b) { return std::towlower(a) == std::towlower(b); });
}

void ApplyRules(std::vector<IconItem>& icons, const std::vector<Rule>& rules) {
    for (auto& it : icons) {
        if (it.pinned) continue;
        for (auto& r : rules) {
            bool hit = false;
            for (auto& ext : r.extMatches) {
                if (IEndsWith(it.path, ext)) { hit = true; break; }
            }
            if (!hit) {
                for (auto& sub : r.pathContains) {
                    if (it.path.find(sub) != std::wstring::npos) { hit = true; break; }
                }
            }
            if (hit) { it.groupId = r.groupId; break; }
        }
    }
}

} // namespace dio
