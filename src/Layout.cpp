#include "Layout.h"
#include <algorithm>

namespace dio {

static constexpr float kGroupWidth  = 260.0f;
static constexpr float kGroupMargin = 16.0f;
static constexpr float kTitleH      = 30.0f;
static constexpr float kIconCell    = 64.0f;
static constexpr float kIconPad     = 8.0f;
static constexpr int   kCols        = 4;

FrameLayout ComputeFrame(
    const std::vector<Group>& groups,
    const std::vector<IconItem>& icons,
    D2D1_SIZE_F canvas)
{
    FrameLayout f;
    f.canvas = canvas;

    std::vector<size_t> order(groups.size());
    for (size_t i = 0; i < groups.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(),
        [&](size_t a, size_t b){ return groups[a].order < groups[b].order; });

    float x = kGroupMargin;
    float y = kGroupMargin;
    float rowH = 0.0f;

    for (size_t gi : order) {
        const auto& g = groups[gi];

        std::vector<size_t> gIcons;
        for (size_t i = 0; i < icons.size(); ++i) {
            if (icons[i].groupId == g.id) gIcons.push_back(i);
        }

        int rows = g.collapsed ? 0 : std::max(1,
            static_cast<int>((gIcons.size() + kCols - 1) / kCols));
        float bodyH  = g.collapsed ? 0.0f : rows * kIconCell + kIconPad;
        float groupH = kTitleH + bodyH;

        if (x + kGroupWidth > canvas.width) {
            x = kGroupMargin;
            y += rowH + kGroupMargin;
            rowH = 0.0f;
        }

        LaidOutGroup lg;
        lg.groupIndex = gi;
        lg.titleBar = D2D1::RectF(x, y, x + kGroupWidth, y + kTitleH);
        lg.body     = D2D1::RectF(x, y + kTitleH, x + kGroupWidth, y + groupH);

        if (!g.collapsed) {
            for (size_t k = 0; k < gIcons.size(); ++k) {
                int col = static_cast<int>(k) % kCols;
                int row = static_cast<int>(k) / kCols;
                float ix = x + kIconPad + col * kIconCell;
                float iy = y + kTitleH + kIconPad + row * kIconCell;
                IconPlacement ip;
                ip.iconIndex = gIcons[k];
                ip.rect = D2D1::RectF(ix, iy,
                    ix + kIconCell - kIconPad,
                    iy + kIconCell - kIconPad);
                lg.icons.push_back(ip);
            }
        }

        f.groups.push_back(std::move(lg));
        rowH = std::max(rowH, groupH);
        x += kGroupWidth + kGroupMargin;
    }

    return f;
}

static bool InRect(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

int HitTestGroup(const FrameLayout& frame, float x, float y) {
    for (const auto& g : frame.groups) {
        if (InRect(g.titleBar, x, y) || InRect(g.body, x, y))
            return static_cast<int>(g.groupIndex);
    }
    return -1;
}

int HitTestIcon(const FrameLayout& frame, float x, float y) {
    for (const auto& g : frame.groups) {
        for (const auto& ip : g.icons) {
            if (InRect(ip.rect, x, y))
                return static_cast<int>(ip.iconIndex);
        }
    }
    return -1;
}

} // namespace dio
