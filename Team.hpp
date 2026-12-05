#pragma once
// TEAM workspace renderer. Compile this header into the client; do not execute remote C++.
#include <imgui.h>
#include <algorithm>
#include <string>

namespace ShaxLayouts { namespace Team {
inline int activeSection = 0;
inline const char* sections[] = {"Overview","Targeting","Visuals","Vehicles","World","Players","Preferences"};
inline void Render(void (*content)() = nullptr) {
    ImGui::SetNextWindowSize(ImVec2(1040, 700), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("TEAM WORKSPACE###ShaxTeamLayout")) { ImGui::End(); return; }
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetWindowPos(), s = ImGui::GetWindowSize();
    dl->AddRectFilled(p, ImVec2(p.x+228,p.y+s.y), IM_COL32(13,25,42,255), 12.f, ImDrawFlags_RoundCornersLeft);
    ImGui::SetCursorPos(ImVec2(22,22)); ImGui::TextColored(ImVec4(.28f,.67f,1.f,1.f),"SHAX / TEAM");
    ImGui::SetCursorPos(ImVec2(22,54)); ImGui::TextDisabled("WORKSPACE");
    ImGui::SetCursorPos(ImVec2(18,96));
    for (int i=0;i<7;i++) {
        if (activeSection==i) ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(35,91,145,255));
        else ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(20,39,62,255));
        if (ImGui::Button(sections[i], ImVec2(188,38))) activeSection=i;
        ImGui::PopStyleColor();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY()+7);
    }
    ImGui::SetCursorPos(ImVec2(258,24)); ImGui::TextDisabled("TEAM CONTROL  /  SHARED SESSION");
    ImGui::SetCursorPos(ImVec2(258,54)); ImGui::Text("%s", sections[activeSection]);
    ImGui::SameLine(); ImGui::SetCursorPosX(s.x-190); ImGui::TextColored(ImVec4(.25f,.85f,.58f,1.f),"● TEAM ONLINE");
    ImGui::SetCursorPos(ImVec2(258,104));
    ImGui::BeginChild("##team_content", ImVec2(-22,-22), true);
    if (content) content();
    else {
        ImGui::Text("Workspace overview"); ImGui::Separator();
        ImGui::TextWrapped("This is the independent TEAM layout shell. Connect the existing feature panel through the content callback.");
        ImGui::Spacing(); ImGui::Columns(3, "team_stats", false);
        ImGui::Text("SESSION"); ImGui::TextColored(ImVec4(.28f,.67f,1.f,1.f),"ACTIVE");
        ImGui::NextColumn(); ImGui::Text("MEMBERS"); ImGui::Text("TEAM");
        ImGui::NextColumn(); ImGui::Text("ACCESS"); ImGui::Text("LICENSED");
        ImGui::Columns(1);
    }
    ImGui::EndChild();
    ImGui::End();
}
}} // namespace ShaxLayouts::Team
