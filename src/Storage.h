#pragma once
#include "Types.h"
#include <filesystem>

namespace dio {

struct Layout {
    std::vector<Group>    groups;
    std::vector<Rule>     rules;
    std::vector<IconItem> icons;
};

std::filesystem::path DefaultLayoutPath();
bool LoadLayout(const std::filesystem::path& p, Layout& out);
bool SaveLayout(const std::filesystem::path& p, const Layout& in);

} // namespace dio
