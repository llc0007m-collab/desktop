#pragma once
#include "Types.h"
#include <filesystem>

namespace dio {

std::filesystem::path UserDesktopPath();
std::filesystem::path PublicDesktopPath();
std::vector<IconItem> ScanDesktopShortcuts();

} // namespace dio
