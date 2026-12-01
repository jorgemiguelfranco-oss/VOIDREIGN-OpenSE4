#pragma once
#include <imgui.h>
#include <algorithm>
#include <cmath>

namespace opense4::client::classic::orbital {
constexpr char keyArt[] = "Pictures/Game/Screens/OrbitalCrown.jpg";
constexpr ImU32 ivory = IM_COL32(241,238,226,255);
constexpr ImU32 brass = IM_COL32(232,190,115,255);
constexpr ImU32 teal = IM_COL32(108,186,186,255);

inline void control(ImDrawList* dl, ImVec2 a, ImVec2 b, float k, bool selected,
                    bool hot, bool down, bool enabled, bool focused) {
    const ImU32 top = down ? IM_COL32(92,75,49,255) : hot ? IM_COL32(51,66,69,255)
        : selected ? IM_COL32(68,59,43,255) : IM_COL32(31,42,46,255);
    const ImU32 base = IM_COL32(12,21,24,255);
    dl->AddRectFilledMultiColor(a,b,top,top,base,base);
    dl->AddLine({a.x,b.y-1},{b.x,b.y-1},IM_COL32(89,101,98,175));
    if (enabled && (selected || hot || down))
        dl->AddRectFilled(a,{a.x+std::max(2.f,3*k),b.y},selected || down ? brass : teal);
    if (focused && enabled) dl->AddRect(a,b,ivory);
}

inline bool menuAction(const char* label, ImVec2 pos, ImVec2 size, ImFont* font,
                       float fontSize, bool primary, bool enabled) {
    ImGui::SetCursorScreenPos(pos);
    ImGui::BeginDisabled(!enabled);
    const bool hit = ImGui::InvisibleButton(label,size,ImGuiButtonFlags_EnableNav);
    const bool focus = ImGui::IsItemFocused();
    auto* dl = ImGui::GetWindowDrawList();
    const bool hot = ImGui::IsItemHovered();
    const ImVec2 end{pos.x+size.x,pos.y+size.y};
    if (primary || hot || focus)
        control(dl,pos,end,fontSize/18.f,primary,hot,ImGui::IsItemActive(),enabled,focus);
    const float h = font->CalcTextSizeA(fontSize,1e6f,0,label).y;
    dl->AddText(font,fontSize,{pos.x+fontSize*.8f,pos.y+(size.y-h)*.5f},
                enabled ? ivory : IM_COL32(142,150,150,255),label);
    ImGui::EndDisabled();
    return hit && enabled;
}
}
