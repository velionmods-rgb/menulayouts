#pragma once
// SHAX / @socialutopia — creator layout inspired by the supplied reference.
// Compile locally. GitHub JSON is runtime configuration; remote C++ is never executed.
#include <imgui.h>
#include <algorithm>

namespace ShaxLayouts { namespace ContentCreator {
inline int topTab = 3;
inline int bottomTab = 0;
inline bool socialOpen = false;
inline bool settingsOpen = false;
inline const char* topTabs[] = {"Combat", "Visuals", "Misc", "Social"};
inline const char* bottomTabs[] = {"Aimbot", "Movement", "World", "Players", "Config", "Loadout", "Settings", "Protection"};

inline ImU32 C(int r,int g,int b,int a=255){ return IM_COL32(r,g,b,a); }
inline void AccentLine(ImDrawList* d, ImVec2 a, ImVec2 b, float thickness=3.f) {
    d->AddLine(a,b,C(0,92,255,255),thickness);
}
inline bool NavButton(const char* label, bool active, ImVec2 size) {
    ImGui::PushStyleColor(ImGuiCol_Button, active ? C(0,76,230,245) : C(8,10,16,215));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, C(0,92,255,235));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, C(0,70,210,255));
    ImGui::PushStyleColor(ImGuiCol_Text, C(238,243,255));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 15.f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.f);
    bool pressed=ImGui::Button(label,size);
    ImGui::PopStyleVar(2); ImGui::PopStyleColor(4);
    return pressed;
}
inline void Card(const char* id,const char* title,const char* subtitle,ImVec2 size,void(*content)()) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg,C(8,10,14,238));
    ImGui::PushStyleColor(ImGuiCol_Border,C(31,35,46,220));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,14.f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize,1.f);
    if(ImGui::BeginChild(id,size,true)) {
        ImDrawList* d=ImGui::GetWindowDrawList();
        ImVec2 p=ImGui::GetWindowPos();
        d->AddRectFilled(ImVec2(p.x+10,p.y+22),ImVec2(p.x+14,p.y+60),C(0,91,255),2.f);
        ImGui::SetCursorPos(ImVec2(24,16));
        ImGui::TextColored(ImVec4(.96f,.97f,1.f,1.f),"%s",title);
        ImGui::SetCursorPos(ImVec2(24,43));
        ImGui::TextDisabled("%s",subtitle);
        ImGui::SetCursorPos(ImVec2(22,82));
        if(content) content();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar(2); ImGui::PopStyleColor(2);
}
inline void Render(void(*leftPanel)()=nullptr, void(*rightPanel)()=nullptr, void(*bottomPanel)()=nullptr) {
    ImGui::SetNextWindowSize(ImVec2(1260,790),ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(980,650),ImVec2(1800,1200));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,24.f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(22,18));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,10.f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg,C(3,5,9,248));
    ImGui::PushStyleColor(ImGuiCol_Border,C(35,42,58,255));
    ImGui::PushStyleColor(ImGuiCol_Text,C(239,243,250));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled,C(154,164,183));
    ImGui::PushStyleColor(ImGuiCol_FrameBg,C(19,22,31));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,C(29,38,57));
    ImGui::PushStyleColor(ImGuiCol_CheckMark,C(0,105,255));
    if(!ImGui::Begin("SHAX###SocialUtopiaCreator",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::End(); ImGui::PopStyleColor(7); ImGui::PopStyleVar(3); return;
    }
    ImDrawList* draw=ImGui::GetWindowDrawList();
    ImVec2 wp=ImGui::GetWindowPos(), ws=ImGui::GetWindowSize();
    draw->AddRect(wp,ImVec2(wp.x+ws.x,wp.y+ws.y),C(31,43,66),24.f,0,1.3f);

    // Header / brand
    ImGui::BeginGroup();
    ImGui::SetCursorPos(ImVec2(28,16));
    ImGui::TextColored(ImVec4(.02f,.36f,1.f,1.f),"SH");
    ImGui::SameLine(0,0); ImGui::TextColored(ImVec4(.92f,.94f,.98f,1.f),"AX");
    ImGui::SetCursorPos(ImVec2(28,42)); ImGui::TextDisabled("@socialutopia");
    ImGui::EndGroup();
    ImGui::SameLine(150,0);
    for(int i=0;i<4;i++) {
        if(i) ImGui::SameLine(8);
        if(NavButton(topTabs[i],topTab==i,ImVec2(166,52))) topTab=i;
    }
    ImGui::SameLine(0,0);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX()+10);
    if(NavButton("DC",socialOpen,ImVec2(52,52))) socialOpen=!socialOpen;
    ImGui::SameLine(8);
    if(NavButton("YT",false,ImVec2(52,52))) {}
    ImGui::SameLine(8);
    if(NavButton("SET",settingsOpen,ImVec2(58,52))) settingsOpen=!settingsOpen;

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // Two-column feature surface. The callbacks render the project's existing controls.
    float avail=ImGui::GetContentRegionAvail().x;
    float gap=20.f, col=(avail-gap)*.5f;
    float panelHeight=ImGui::GetContentRegionAvail().y-102.f;
    if(panelHeight<300.f) panelHeight=300.f;
    Card("##social_left",topTab==0?"Trigger":topTab==1?"Visuals":topTab==2?"Misc":"Social",
         topTab==0?"Trigger Configuration":topTab==1?"Visual Configuration":topTab==2?"General Configuration":"Social Configuration",
         ImVec2(col,panelHeight),leftPanel);
    ImGui::SameLine(0,gap);
    Card("##social_right",topTab==0?"Filters":topTab==1?"Display":topTab==2?"Options":"Filters",
         topTab==0?"Ignore":topTab==1?"Overlay & Visibility":topTab==2?"Behavior":"Privacy & Ignore",
         ImVec2(col,panelHeight),rightPanel);

    // Compact bottom dock matching the supplied SHAX reference.
    ImGui::SetCursorPosY(ImGui::GetWindowHeight()-78.f);
    ImGui::SetCursorPosX((ImGui::GetWindowWidth()-760.f)*.5f);
    ImGui::PushStyleColor(ImGuiCol_ChildBg,C(7,9,14,245));
    ImGui::PushStyleColor(ImGuiCol_Border,C(35,42,58,255));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,13.f);
    ImGui::BeginChild("##social_dock",ImVec2(760,58),true);
    for(int i=0;i<8;i++) {
        if(i) ImGui::SameLine(0,5);
        char label[32]; ImFormatString(label,sizeof(label),"%s",bottomTabs[i]);
        if(NavButton(label,bottomTab==i,ImVec2(i==0?112.f:78.f,40.f))) bottomTab=i;
    }
    ImGui::EndChild();
    ImGui::PopStyleVar(); ImGui::PopStyleColor(2);
    ImGui::SameLine();
    ImGui::TextDisabled("ALT + T  |  Open Search");
    if(bottomPanel) bottomPanel();

    ImGui::End();
    ImGui::PopStyleColor(7); ImGui::PopStyleVar(3);
}
}} // namespace ShaxLayouts::ContentCreator
