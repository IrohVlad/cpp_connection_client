#include "../imgui/imgui.h"

#include "button.h"

ImVec4 Lerp(const ImVec4& a, const ImVec4& b, float t)
{
    return ImVec4(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    );
}

bool FancyButton(const char* label, ImVec2 size)
{
    ImGui::PushID(label);

    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("##btn", size);

    bool hovered = ImGui::IsItemHovered();
    bool pressed = ImGui::IsItemActive();

    static float hover_anim = 0.0f;
    float target = hovered ? 1.0f : 0.0f;
    hover_anim += (target - hover_anim) * 8.0f * ImGui::GetIO().DeltaTime;

    ImVec4 col_normal(0.20f, 0.22f, 0.25f, 1.0f);
    ImVec4 col_hover(0.35f, 0.45f, 0.90f, 1.0f);
    ImVec4 col = Lerp(col_normal, col_hover, hover_anim);

    float rounding = 12.0f;

    ImDrawList* draw = ImGui::GetWindowDrawList();

    // Тень
    draw->AddRectFilled(
        ImVec2(pos.x, pos.y + 4),
        ImVec2(pos.x + size.x, pos.y + size.y + 4),
        IM_COL32(0, 0, 0, 80),
        rounding
    );

    // Кнопка
    draw->AddRectFilled(
        pos,
        ImVec2(pos.x + size.x, pos.y + size.y),
        ImGui::GetColorU32(col),
        rounding
    );

    // Текст
    ImVec2 text_size = ImGui::CalcTextSize(label);
    ImVec2 text_pos = ImVec2(pos.x + (size.x - text_size.x) * 0.5f, pos.y + (size.y - text_size.y) * 0.5f);
    draw->AddText(text_pos, IM_COL32_WHITE, label);

    ImGui::PopID();

    return ImGui::IsItemClicked();
}