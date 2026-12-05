#pragma once
// SPECIAL console renderer. Compile this header into the client; do not execute remote C++.
#include <imgui.h>
#include <string>

namespace ShaxLayouts { namespace Special {
inline int activePage = 0;
inline const char* pages[] = {"Command","Visuals","Vehicles","Players","World","Utilities","Settings"};
inline void Render(void (*content)() = nullptr) {
    ImGui::SetNextWindowSize(ImVec2(980, 660), ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg,IM_COL32(10,8,18,255));
    if(!ImGui::Begin("SPECIAL ACCESS // CONSOLE###ShaxSpecialLayout")) { ImGui::End(); ImGui::PopStyleColor(); ImGui::PopStyleVar(); return; }
    ImDrawList* d=ImGui::GetWindowDrawList(); ImVec2 a=ImGui::GetWindowPos(), b=ImGui::GetWindowSize();
    d->AddRectFilled(ImVec2(a.x,a.y+ImGui::GetFrameHeight()),ImVec2(a.x+b.x,a.y+ImGui::GetFrameHeight()+3),IM_COL32(180,92,255,255));
    ImGui::TextColored(ImVec4(.72f,.42f,1.f,1.f),"SPECIAL ACCESS"); ImGui::SameLine(); ImGui::TextDisabled("SECURE SESSION / LEVEL 04");
    ImGui::Separator();
    ImGui::BeginChild("##special_nav",ImVec2(174,-1),true);
    for(int i=0;i<7;i++){ char label[64]; ImFormatString(label,sizeof(label),"%02d   %s",i+1,pages[i]); if(ImGui::Selectable(label,activePage==i,0,ImVec2(150,34)))activePage=i; }
    ImGui::EndChild(); ImGui::SameLine();
    ImGui::BeginChild("##special_panel",ImVec2(0,-1),true);
    ImGui::TextColored(ImVec4(.72f,.42f,1.f,1.f),"// %s",pages[activePage]); ImGui::Separator();
    if(content)content(); else { ImGui::Text("Secure control panel"); ImGui::TextDisabled("Independent SPECIAL layout shell."); ImGui::Spacing(); ImGui::Button("Initialize panel",ImVec2(180,36)); }
    ImGui::EndChild(); ImGui::End(); ImGui::PopStyleColor(); ImGui::PopStyleVar();
}
}} // namespace ShaxLayouts::Special
