#pragma once
// ADMIN control-center renderer. Compile this header into the client; do not execute remote C++.
#include <imgui.h>
#include <string>

namespace ShaxLayouts { namespace Admin {
inline int activeModule = 0;
inline const char* modules[] = {"Dashboard","Users","Licenses","Visuals","System","Logs","Settings"};
inline void Render(void (*content)() = nullptr) {
    ImGui::SetNextWindowSize(ImVec2(1120,740),ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,10.f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg,IM_COL32(9,13,18,255));
    if(!ImGui::Begin("ADMIN CONTROL CENTER###ShaxAdminLayout")){ImGui::End();ImGui::PopStyleColor();ImGui::PopStyleVar();return;}
    ImGui::BeginChild("##admin_sidebar",ImVec2(190,-1),true);
    ImGui::TextColored(ImVec4(1.f,.33f,.40f,1.f),"SHAX / ADMIN"); ImGui::TextDisabled("CONTROL CENTER"); ImGui::Separator();
    for(int i=0;i<7;i++) if(ImGui::Selectable(modules[i],activeModule==i,0,ImVec2(164,36)))activeModule=i;
    ImGui::EndChild(); ImGui::SameLine();
    ImGui::BeginChild("##admin_main",ImVec2(0,-1),false);
    ImGui::TextDisabled("SYSTEM OPERATIONS  /  PRIVILEGED ACCESS");
    ImGui::Text("%s",modules[activeModule]); ImGui::SameLine(); ImGui::SetCursorPosX(ImGui::GetWindowWidth()-135);
    ImGui::TextColored(ImVec4(.25f,.85f,.58f,1.f),"● SYSTEM READY"); ImGui::Separator();
    if(content)content(); else {
        ImGui::Columns(3,"admin_metrics",false);
        ImGui::BeginChild("##admin_metric1",ImVec2(0,92),true); ImGui::TextDisabled("LICENSE SERVICE"); ImGui::TextColored(ImVec4(1.f,.33f,.40f,1.f),"CONNECTED"); ImGui::EndChild(); ImGui::NextColumn();
        ImGui::BeginChild("##admin_metric2",ImVec2(0,92),true); ImGui::TextDisabled("LAYOUT CATALOG"); ImGui::Text("REMOTE"); ImGui::EndChild(); ImGui::NextColumn();
        ImGui::BeginChild("##admin_metric3",ImVec2(0,92),true); ImGui::TextDisabled("ACCESS MODE"); ImGui::Text("ADMIN"); ImGui::EndChild(); ImGui::Columns(1);
        ImGui::Spacing(); ImGui::Text("Operations"); ImGui::Separator();
        ImGui::TextWrapped("Independent administration surface. Connect the existing admin feature panel through the content callback.");
    }
    ImGui::EndChild(); ImGui::End(); ImGui::PopStyleColor(); ImGui::PopStyleVar();
}
}} // namespace ShaxLayouts::Admin
