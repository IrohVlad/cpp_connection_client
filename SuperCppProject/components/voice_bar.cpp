#include "voice_bar.h"
#include "../imgui/imgui.h"

void setVoiceBar() {
	ImGui::BeginChild("voice_bar", ImVec2(0, 240.0f));

	ImDrawList* draw_list = ImGui::GetWindowDrawList();

	ImVec2 window_size = ImGui::GetWindowSize();

	ImGui::InvisibleButton("voice", ImVec2(window_size.x, 240), ImGuiButtonFlags_None);


	float padding = 70.0f;

	ImVec2 p0 = ImGui::GetItemRectMin();
	ImVec2 p1 = ImGui::GetItemRectMax();

	ImU32 color_fill = IM_COL32(0, 128, 0, 128); // Semi-transparent red

	draw_list->AddRectFilled(ImVec2(p0.x + padding, p0.y + padding), ImVec2(p1.x - padding, p1.y - padding), color_fill);

	ImGui::EndChild();
}