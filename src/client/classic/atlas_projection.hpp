#pragma once
#include "core/math.hpp"
#include "game/galaxy.hpp"
#include <algorithm>
#include <span>

namespace opense4::client::classic {
// Both charts and their hit tests use this projection. Light-year distances
// continue to use galaxy coordinates, independently of chart magnification.
struct AtlasProjection {
    Vec2 origin;
    float cw, ch;
};
inline AtlasProjection fitAtlas(Rect plot, std::span<const game::StarSystem> systems) {
    Vec2 lo{}, hi{};
    if (!systems.empty()) {
        lo = hi = {float(systems.front().position.x),float(systems.front().position.y)};
        for (const auto& system : systems) {
            const auto p = system.position;
            lo = {std::min(lo.x,float(p.x)),std::min(lo.y,float(p.y))};
            hi = {std::max(hi.x,float(p.x)),std::max(hi.y,float(p.y))};
        }
    }
    const auto span = hi-lo;
    const float sx = plot.size().x/std::max(8.f,span.x+1);
    const float sy = plot.size().y/std::max(6.f,span.y+1);
    const float cw = std::min(sx,sy*1.65f), ch = std::min(sy,sx*1.65f);
    return {plot.center()-Vec2{(lo.x+hi.x+1)*cw*.5f,(lo.y+hi.y+1)*ch*.5f},cw,ch};
}
}
