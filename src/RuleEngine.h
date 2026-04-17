#pragma once
#include "Types.h"

namespace dio {

// Assigns a groupId to every non-pinned icon based on the first matching rule.
void ApplyRules(std::vector<IconItem>& icons, const std::vector<Rule>& rules);

} // namespace dio
