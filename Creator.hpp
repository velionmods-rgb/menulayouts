#pragma once
// CREATOR STUDIO renderer. Compile this header into the client; do not execute remote C++.
#include <imgui.h>
#include <string>

namespace ShaxLayouts { namespace Creator {
inline int activeTool = 0;
inline const char* tools[] = {"Studio","Visuals","Vehicles","Players","World","Utilities","Settings"};
inline void Render(void (*content)() = nullptr) {
    ImGui::SetNextWindowSize(ImVec2(1080, 720), ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 18.f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 14.f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(17,15,27,255));
    if (!ImGui::Begin("CREATOR STUDIO###ShaxCreatorLayout")) { ImGui::End(); ImGui::PopStyleColor(); ImGui::PopStyleVar(2); return; }
    ImGui::TextColored(ImVec4(.78f,.49f,1.f,1.f),"CREATOR"); ImGui::SameLine(); ImGui::TextDisabled("/ YOUR WORKSPACE");
    ImGui::Separator();
    ImGui::BeginChild("##creator_rail", ImVec2(154,-1), true);
    for(int i=0;i<7;i++) if(ImGui::Selectable(tools[i],activeTool==i,0,ImVec2(130,38))) activeTool=i;
    ImGui::EndChild(); ImGui::SameLine();
    ImGui::BeginChild("##creator_canvas", ImVec2(0,-1), true);
    ImGui::Text("%s",tools[activeTool]); ImGui::TextDisabled("CREATIVE CONTROL SURFACE"); ImGui::Separator();
    if(content) content();
    else {
        ImGui::TextWrapped("A dedicated creator workspace with its own tool rail and canvas.");
        ImGui::Spacing(); ImGui::Button("New workspace",ImVec2(150,36)); ImGui::SameLine();
        ImGui::Button("Manage tools",ImVec2(150,36));
        ImGui::Spacing(); ImGui::BeginChild("##creator_preview",ImVec2(0,250),true);
        ImGui::Text("CANVAS PREVIEW"); ImGui::Separator();
        ImGui::TextDisabled("Your existing feature content can be rendered here via the content callback.");
        ImGui::EndChild();
    }
    ImGui::EndChild(); ImGui::End(); ImGui::PopStyleColor(); ImGui::PopStyleVar(2);
}
}} // namespace ShaxLayouts::Creator
