#pragma once
#include "Types.h"
#include <d2d1.h>

namespace dio {

struct IconPlacement {
    size_t       iconIndex;
    D2D1_RECT_F  rect;
};

struct LaidOutGroup {
    size_t                       groupIndex;
    D2D1_RECT_F                  titleBar;
    D2D1_RECT_F                  body;
    std::vector<IconPlacement>   icons;
};

struct FrameLayout {
    std::vector<LaidOutGroup> groups;
    D2D1_SIZE_F               canvas{0, 0};
};

// Lay groups out left-to-right, wrapping; icons in a grid inside each body.
FrameLayout ComputeFrame(
    const std::vector<Group>& groups,
    const std::vector<IconItem>& icons,
    D2D1_SIZE_F canvas);

// Returns index into the original groups/icons vectors, or -1 if no hit.
int HitTestGroup(const FrameLayout& frame, float x, float y);
int HitTestIcon(const FrameLayout& frame, float x, float y);

} // namespace dio
