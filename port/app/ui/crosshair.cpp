#include "ui/crosshair.h"

#include <algorithm>
#include <imgui.h>

namespace App::Ui {

void DrawCrosshair(float y_fraction) {
    const ImGuiIO& io = ImGui::GetIO();
    ImDrawList* draw = ImGui::GetForegroundDrawList();
    const float em = ImGui::GetFontSize();
    const ImVec2 c(io.DisplaySize.x * 0.5f, io.DisplaySize.y * std::clamp(y_fraction, 0.0f, 1.0f));
    const float gap = em * 0.35f;   // the empty middle
    const float length = em * 0.9f; // each tick
    const float thickness = std::max(1.5f, em * 0.12f);
    const ImU32 shadow = IM_COL32(0, 0, 0, 150);
    const ImU32 amber = IM_COL32(235, 160, 51, 235);  // the hint's amber
    // each tick twice: a dark, thicker one under the bright one, so it reads on any background
    for (const bool top : {true, false}) {
        const ImU32 color = top ? amber : shadow;
        const float t = top ? thickness : thickness + 2.0f;
        draw->AddLine(ImVec2(c.x - gap - length, c.y), ImVec2(c.x - gap, c.y), color, t);
        draw->AddLine(ImVec2(c.x + gap, c.y), ImVec2(c.x + gap + length, c.y), color, t);
        draw->AddLine(ImVec2(c.x, c.y - gap - length), ImVec2(c.x, c.y - gap), color, t);
        draw->AddLine(ImVec2(c.x, c.y + gap), ImVec2(c.x, c.y + gap + length), color, t);
    }
    draw->AddCircleFilled(c, thickness * 0.9f, shadow);
    draw->AddCircleFilled(c, thickness * 0.55f, amber);
}

} // namespace App::Ui
