#pragma once
#include <imgui.h>
#include "Toggles.hpp"
#include <algorithm>
namespace vanta::utils {
inline void DrawToggle(const char* label, bool* value) {
    ImGui::Checkbox(label, value);
}
inline void DrawSlider(const char* label, float* value, float min, float max, const char* format = "%.2f") {
    ImGui::SliderFloat(label, value, min, max, format);
}
inline bool DrawInputWithSet(const char* label, std::string* value, int uniqueId) {
    char buffer[64];
    size_t len = std::min(value->size(), sizeof(buffer) - 1);
    std::copy(value->begin(), value->begin() + len, buffer);
    buffer[len] = '\0';
    float labelWidth = ImGui::CalcTextSize(label).x;
    float buttonWidth = 40.f;
    float spacing = ImGui::GetStyle().ItemSpacing.x * 3.f;
    float availableWidth = ImGui::GetContentRegionAvail().x - labelWidth - buttonWidth - spacing;
    if (availableWidth < 50.f) availableWidth = 50.f;
    ImGui::Text("%s", label);
    ImGui::SameLine();
    ImGui::PushID(uniqueId);
    ImGui::SetNextItemWidth(availableWidth);
    bool changed = ImGui::InputText("##input", buffer, sizeof(buffer));
    if (changed) {
        *value = std::string(buffer);
    }
    ImGui::SameLine();
    bool clicked = ImGui::Button("SET", ImVec2(buttonWidth, 0));
    ImGui::PopID();
    return clicked;
}
inline bool DrawSidebarButton(const char* label, bool isActive) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.12f, 0.12f, 0.12f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.18f, 0.18f, 0.18f, 1.0f));
    if (isActive) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.55f, 0.55f, 1.0f));
    }
    bool clicked = ImGui::Button(label, ImVec2(-1, 0));
    if (isActive) {
        ImGui::PopStyleColor(4);
    } else {
        ImGui::PopStyleColor(3);
    }
    return clicked;
}
inline void DrawToggleWithStar(const char* label, bool* value, const char* popupId) {
    ImGui::Checkbox(label, value);
    ImGui::SameLine();
    if (ImGui::Button("★", ImVec2(24, 0))) {
        ImGui::OpenPopup(popupId);
    }
}
}