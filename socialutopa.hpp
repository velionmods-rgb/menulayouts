#pragma once
// SHAX / @socialutopia — 1:1 Reference Match
// Compile locally. GitHub JSON is runtime configuration; remote C++ is never executed.
#include <imgui.h>
#include <imgui_internal.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace ShaxLayouts {
namespace ContentCreator {

    inline int topTab = 3;
    inline int bottomTab = 0;
    inline bool socialOpen = false;
    inline bool settingsOpen = false;
    inline bool searchOpen = false;

    inline const char* topTabs[] = { "Combat", "Visuals", "Misc", "Social" };
    inline const char* bottomTabs[] = {
        "Aimbot", "Movement", "World", "Players",
        "Config", "Loadout", "Settings", "Protection"
    };

    inline ImU32 C(int r, int g, int b, int a = 255) { return IM_COL32(r, g, b, a); }

    // -------------------------------------------------------------------------
    // Vektor-Icons (exakt an die Icons aus dem Screenshot angelehnt)
    // -------------------------------------------------------------------------
    enum class IconType {
        Crosshair, Eye, Wrench, Users,
        Discord, YouTube, Gear,
        Movement, Grid, PlayerAdd, Save, DocCheck, Shield, Search
    };

    inline void DrawVectorIcon(ImDrawList* d, IconType type, ImVec2 center, float r, ImU32 col) {
        const float t = 1.55f;
        switch (type) {
            case IconType::Crosshair: {
                d->AddCircle(center, r * 0.65f, col, 24, t);
                d->AddCircleFilled(center, r * 0.14f, col, 12);
                d->AddLine(ImVec2(center.x - r * 0.95f, center.y), ImVec2(center.x - r * 0.42f, center.y), col, t);
                d->AddLine(ImVec2(center.x + r * 0.42f, center.y), ImVec2(center.x + r * 0.95f, center.y), col, t);
                d->AddLine(ImVec2(center.x, center.y - r * 0.95f), ImVec2(center.x, center.y - r * 0.42f), col, t);
                d->AddLine(ImVec2(center.x, center.y + r * 0.42f), ImVec2(center.x, center.y + r * 0.95f), col, t);
                break;
            }
            case IconType::Eye: {
                ImVec2 p0(center.x - r * 0.95f, center.y), p1(center.x + r * 0.95f, center.y);
                d->AddBezierQuadratic(p0, ImVec2(center.x, center.y - r * 0.85f), p1, col, t);
                d->AddBezierQuadratic(p0, ImVec2(center.x, center.y + r * 0.85f), p1, col, t);
                d->AddCircle(center, r * 0.30f, col, 16, t);
                break;
            }
            case IconType::Wrench: {
                d->AddLine(ImVec2(center.x - r * 0.62f, center.y + r * 0.62f),
                           ImVec2(center.x + r * 0.32f, center.y - r * 0.32f), col, t + 0.4f);
                d->AddCircle(ImVec2(center.x + r * 0.42f, center.y - r * 0.42f), r * 0.40f, col, 16, t);
                break;
            }
            case IconType::Users: {
                d->AddCircleFilled(ImVec2(center.x - r * 0.28f, center.y - r * 0.25f), r * 0.26f, col, 16);
                d->AddCircleFilled(ImVec2(center.x + r * 0.36f, center.y - r * 0.20f), r * 0.21f, col, 16);
                d->AddRectFilled(ImVec2(center.x - r * 0.72f, center.y + r * 0.14f),
                                 ImVec2(center.x + r * 0.18f, center.y + r * 0.62f), col, r * 0.24f);
                d->AddRectFilled(ImVec2(center.x + r * 0.10f, center.y + r * 0.20f),
                                 ImVec2(center.x + r * 0.76f, center.y + r * 0.58f), col, r * 0.20f);
                break;
            }
            case IconType::Discord: {
                d->AddRectFilled(ImVec2(center.x - r * 0.86f, center.y - r * 0.54f),
                                 ImVec2(center.x + r * 0.86f, center.y + r * 0.54f), col, r * 0.44f);
                ImU32 eyeCol = C(9, 12, 18, 255);
                d->AddCircleFilled(ImVec2(center.x - r * 0.30f, center.y - r * 0.02f), r * 0.18f, eyeCol, 12);
                d->AddCircleFilled(ImVec2(center.x + r * 0.30f, center.y - r * 0.02f), r * 0.18f, eyeCol, 12);
                break;
            }
            case IconType::YouTube: {
                d->AddRectFilled(ImVec2(center.x - r * 0.88f, center.y - r * 0.58f),
                                 ImVec2(center.x + r * 0.88f, center.y + r * 0.58f), col, r * 0.26f);
                ImU32 playCol = C(9, 12, 18, 255);
                d->AddTriangleFilled(
                    ImVec2(center.x - r * 0.20f, center.y - r * 0.28f),
                    ImVec2(center.x - r * 0.20f, center.y + r * 0.28f),
                    ImVec2(center.x + r * 0.34f, center.y), playCol);
                break;
            }
            case IconType::Gear: {
                d->AddCircle(center, r * 0.52f, col, 20, t);
                d->AddCircle(center, r * 0.20f, col, 14, t);
                for (int i = 0; i < 8; ++i) {
                    float a = i * 3.1415926f * 0.25f;
                    d->AddLine(
                        ImVec2(center.x + std::cos(a) * r * 0.55f, center.y + std::sin(a) * r * 0.55f),
                        ImVec2(center.x + std::cos(a) * r * 0.82f, center.y + std::sin(a) * r * 0.82f),
                        col, t);
                }
                break;
            }
            case IconType::Movement: {
                d->AddCircle(ImVec2(center.x, center.y - r * 0.55f), r * 0.22f, col, 14, t);
                d->AddLine(ImVec2(center.x, center.y - r * 0.28f), ImVec2(center.x, center.y + r * 0.22f), col, t);
                d->AddLine(ImVec2(center.x - r * 0.52f, center.y - r * 0.04f), ImVec2(center.x + r * 0.52f, center.y - r * 0.04f), col, t);
                d->AddLine(ImVec2(center.x, center.y + r * 0.22f), ImVec2(center.x - r * 0.38f, center.y + r * 0.76f), col, t);
                d->AddLine(ImVec2(center.x, center.y + r * 0.22f), ImVec2(center.x + r * 0.38f, center.y + r * 0.76f), col, t);
                break;
            }
            case IconType::Grid: {
                for (int gx = -1; gx <= 1; ++gx) {
                    for (int gy = -1; gy <= 1; ++gy) {
                        d->AddCircleFilled(ImVec2(center.x + gx * r * 0.45f, center.y + gy * r * 0.45f), r * 0.13f, col, 10);
                    }
                }
                break;
            }
            case IconType::PlayerAdd: {
                d->AddCircle(ImVec2(center.x - r * 0.18f, center.y - r * 0.28f), r * 0.26f, col, 16, t);
                d->AddBezierQuadratic(
                    ImVec2(center.x - r * 0.64f, center.y + r * 0.58f),
                    ImVec2(center.x - r * 0.18f, center.y + r * 0.04f),
                    ImVec2(center.x + r * 0.28f, center.y + r * 0.58f), col, t);
                d->AddLine(ImVec2(center.x + r * 0.56f, center.y + r * 0.12f), ImVec2(center.x + r * 0.56f, center.y + r * 0.54f), col, t);
                d->AddLine(ImVec2(center.x + r * 0.35f, center.y + r * 0.33f), ImVec2(center.x + r * 0.77f, center.y + r * 0.33f), col, t);
                break;
            }
            case IconType::Save: {
                d->AddRect(ImVec2(center.x - r * 0.64f, center.y - r * 0.64f),
                           ImVec2(center.x + r * 0.64f, center.y + r * 0.64f), col, 2.5f, 0, t);
                d->AddRect(ImVec2(center.x - r * 0.32f, center.y - r * 0.64f),
                           ImVec2(center.x + r * 0.24f, center.y - r * 0.18f), col, 1.f, 0, t - 0.2f);
                d->AddRect(ImVec2(center.x - r * 0.34f, center.y + r * 0.14f),
                           ImVec2(center.x + r * 0.34f, center.y + r * 0.64f), col, 1.f, 0, t - 0.2f);
                break;
            }
            case IconType::DocCheck: {
                d->AddRect(ImVec2(center.x - r * 0.54f, center.y - r * 0.68f),
                           ImVec2(center.x + r * 0.54f, center.y + r * 0.68f), col, 2.f, 0, t);
                d->AddLine(ImVec2(center.x - r * 0.25f, center.y + r * 0.15f),
                           ImVec2(center.x - r * 0.02f, center.y + r * 0.38f), col, t);
                d->AddLine(ImVec2(center.x - r * 0.02f, center.y + r * 0.38f),
                           ImVec2(center.x + r * 0.34f, center.y - r * 0.04f), col, t);
                break;
            }
            case IconType::Shield: {
                ImVec2 pts[6] = {
                    ImVec2(center.x, center.y - r * 0.74f),
                    ImVec2(center.x + r * 0.62f, center.y - r * 0.42f),
                    ImVec2(center.x + r * 0.48f, center.y + r * 0.30f),
                    ImVec2(center.x, center.y + r * 0.76f),
                    ImVec2(center.x - r * 0.48f, center.y + r * 0.30f),
                    ImVec2(center.x - r * 0.62f, center.y - r * 0.42f)
                };
                d->AddPolyline(pts, 6, col, ImDrawFlags_Closed, t);
                break;
            }
            case IconType::Search: {
                d->AddCircle(ImVec2(center.x - r * 0.16f, center.y - r * 0.16f), r * 0.48f, col, 16, t);
                d->AddLine(ImVec2(center.x + r * 0.18f, center.y + r * 0.18f),
                           ImVec2(center.x + r * 0.68f, center.y + r * 0.68f), col, t + 0.3f);
                break;
            }
        }
    }

    // -------------------------------------------------------------------------
    // Gestapeltes SH / AX Logo mit Versatz wie im Screenshot
    // -------------------------------------------------------------------------
    inline void DrawShaxLogo(ImDrawList* d, ImVec2 pos) {
        ImFont* font = ImGui::GetFont();
        float sz = ImGui::GetFontSize() * 1.55f;

        // "SH" links oben in Royal-Blau
        d->AddText(font, sz, pos, C(12, 98, 255, 255), "SH");
        d->AddText(font, sz, ImVec2(pos.x + 1.2f, pos.y), C(12, 98, 255, 255), "SH");

        // "AX" leicht nach rechts eingerückt darunter in Weiß (1:1 wie im Bild)
        ImVec2 axPos(pos.x + 11.f, pos.y + sz * 0.84f);
        d->AddText(font, sz, axPos, C(238, 242, 250, 255), "AX");
        d->AddText(font, sz, ImVec2(axPos.x + 1.2f, axPos.y), C(238, 242, 250, 255), "AX");
    }

    // -------------------------------------------------------------------------
    // Pill-Button für Top-Tabs, Utility-Buttons & Bottom-Dock
    // -------------------------------------------------------------------------
    inline bool PillNavButton(const char* id, const char* label, IconType icon, bool active, ImVec2 size, bool iconOnly = false) {
        ImGuiWindow* win = ImGui::GetCurrentWindow();
        if (win->SkipItems) return false;

        ImVec2 pos = win->DC.CursorPos;
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ImGuiID itemId = win->GetID(id);
        ImGui::ItemSize(size);
        if (!ImGui::ItemAdd(bb, itemId)) return false;

        bool hovered = false, held = false;
        bool pressed = ImGui::ButtonBehavior(bb, itemId, &hovered, &held);

        ImDrawList* d = ImGui::GetWindowDrawList();
        const float rounding = 11.f;

        if (active) {
            d->AddRectFilled(ImVec2(bb.Min.x - 2.f, bb.Min.y - 2.f),
                             ImVec2(bb.Max.x + 2.f, bb.Max.y + 2.f),
                             C(10, 92, 255, 38), rounding + 2.f);
            d->AddRectFilledMultiColor(bb.Min, bb.Max,
                                       C(16, 112, 255, 255), C(16, 112, 255, 255),
                                       C(0, 62, 205, 255), C(0, 62, 205, 255));
            d->AddRect(bb.Min, bb.Max, C(58, 140, 255, 190), rounding, 0, 1.f);
        } else {
            ImU32 bg = hovered ? C(16, 20, 29, 255) : C(11, 14, 21, 255);
            d->AddRectFilled(bb.Min, bb.Max, bg, rounding);
            d->AddRect(bb.Min, bb.Max, hovered ? C(34, 42, 58, 240) : C(22, 27, 38, 220), rounding, 0, 1.f);
        }

        ImU32 textCol = active ? C(245, 248, 255, 255) : (hovered ? C(225, 232, 245, 255) : C(152, 162, 182, 255));
        ImU32 iconCol = active ? C(245, 248, 255, 255) : C(18, 106, 255, 255);

        if (iconOnly) {
            DrawVectorIcon(d, icon, bb.GetCenter(), 7.8f, active ? C(245, 248, 255, 255) : C(132, 142, 162, 255));
        } else {
            ImVec2 textSz = ImGui::CalcTextSize(label);
            const float iconR = 7.2f;
            const float gap = 8.5f;
            float totalW = (iconR * 2.f) + gap + textSz.x;
            float startX = bb.Min.x + (size.x - totalW) * 0.5f;
            DrawVectorIcon(d, icon, ImVec2(startX + iconR, bb.GetCenter().y), iconR, iconCol);
            d->AddText(ImVec2(startX + (iconR * 2.f) + gap, bb.GetCenter().y - textSz.y * 0.5f), textCol, label);
        }

        return pressed;
    }

    // -------------------------------------------------------------------------
    // Toggle-Switch exakt wie im Bild (Ring-Knob rechts bei ON, Punkt links bei OFF)
    // -------------------------------------------------------------------------
    inline bool ToggleSwitch(const char* label, bool* v) {
        ImGuiWindow* win = ImGui::GetCurrentWindow();
        if (win->SkipItems) return false;

        ImDrawList* d = ImGui::GetWindowDrawList();
        float availW = ImGui::GetContentRegionAvail().x;
        float rowH = 38.f;
        ImVec2 pos = win->DC.CursorPos;
        ImRect bb(pos, ImVec2(pos.x + availW, pos.y + rowH));

        ImGuiID id = win->GetID(label);
        ImGui::ItemSize(ImVec2(availW, rowH));
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered = false, held = false;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);
        if (pressed) *v = !(*v);

        d->AddText(ImVec2(pos.x, pos.y + (rowH - ImGui::GetTextLineHeight()) * 0.5f),
                   C(218, 224, 236, 255), label);

        const float swW = 38.f, swH = 20.f;
        ImVec2 swMin(bb.Max.x - swW, pos.y + (rowH - swH) * 0.5f);
        ImVec2 swMax(bb.Max.x, swMin.y + swH);
        float cy = (swMin.y + swMax.y) * 0.5f;

        if (*v) {
            d->AddRectFilled(swMin, swMax, C(12, 96, 255, 255), swH * 0.5f);
            float knobX = swMax.x - swH * 0.5f;
            d->AddCircleFilled(ImVec2(knobX, cy), 6.2f, C(8, 12, 20, 255), 18);
            d->AddCircle(ImVec2(knobX, cy), 6.2f, C(110, 175, 255, 255), 18, 1.5f);
        } else {
            d->AddRectFilled(swMin, swMax, C(24, 28, 38, 255), swH * 0.5f);
            d->AddRect(swMin, swMax, C(36, 42, 56, 255), swH * 0.5f, 0, 1.f);
            float knobX = swMin.x + swH * 0.5f;
            d->AddCircleFilled(ImVec2(knobX, cy), 5.2f, C(12, 14, 20, 255), 16);
            d->AddCircle(ImVec2(knobX, cy), 5.2f, C(68, 76, 92, 255), 16, 1.2f);
        }
        return pressed;
    }

    // -------------------------------------------------------------------------
    // Slider mit Wert-Box rechts oben (exakt wie "Delay before shot (ms)  1.0")
    // -------------------------------------------------------------------------
    inline bool StyledSlider(const char* label, float* v, float v_min, float v_max, const char* fmt = "%.1f") {
        ImGui::PushID(label);
        float availW = ImGui::GetContentRegionAvail().x;
        ImGui::TextColored(ImVec4(0.86f, 0.88f, 0.93f, 1.f), "%s", label);

        char valBuf[32];
        std::snprintf(valBuf, sizeof(valBuf), fmt, *v);
        ImVec2 valSz = ImGui::CalcTextSize(valBuf);
        ImGui::SameLine(availW - valSz.x - 12.f);

        ImDrawList* d = ImGui::GetWindowDrawList();
        ImVec2 bPos = ImGui::GetCursorScreenPos();
        d->AddRectFilled(ImVec2(bPos.x - 7.f, bPos.y - 2.f),
                         ImVec2(bPos.x + valSz.x + 7.f, bPos.y + valSz.y + 2.f),
                         C(16, 19, 27, 255), 5.f);
        d->AddRect(ImVec2(bPos.x - 7.f, bPos.y - 2.f),
                   ImVec2(bPos.x + valSz.x + 7.f, bPos.y + valSz.y + 2.f),
                   C(28, 34, 46, 255), 5.f);
        ImGui::TextColored(ImVec4(0.88f, 0.91f, 0.96f, 1.f), "%s", valBuf);

        ImGui::Spacing();
        ImVec2 sPos = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton("##track", ImVec2(availW, 16.f));
        if (ImGui::IsItemActive()) {
            float t = std::clamp((ImGui::GetIO().MousePos.x - sPos.x) / availW, 0.f, 1.f);
            *v = v_min + t * (v_max - v_min);
        }

        float norm = std::clamp((*v - v_min) / (v_max - v_min), 0.f, 1.f);
        float cy = sPos.y + 8.f;
        d->AddRectFilled(ImVec2(sPos.x, cy - 2.f), ImVec2(sPos.x + availW, cy + 2.f), C(22, 26, 36, 255), 2.f);
        d->AddRectFilled(ImVec2(sPos.x, cy - 2.f), ImVec2(sPos.x + availW * norm, cy + 2.f), C(12, 96, 255, 255), 2.f);
        d->AddCircleFilled(ImVec2(sPos.x + availW * norm, cy), 5.5f, C(16, 112, 255, 255), 18);

        ImGui::Spacing();
        ImGui::PopID();
        return ImGui::IsItemActive();
    }

    // -------------------------------------------------------------------------
    // Dunkle Card ohne störende Trennlinie zwischen links & rechts
    // -------------------------------------------------------------------------
    inline void Card(const char* id, const char* title, const char* subtitle, ImVec2 size, void(*content)()) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, C(7, 9, 14, 238));
        ImGui::PushStyleColor(ImGuiCol_Border, C(16, 20, 29, 200));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 14.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.f, 20.f));

        if (ImGui::BeginChild(id, size, true, ImGuiWindowFlags_NoScrollbar)) {
            ImDrawList* d = ImGui::GetWindowDrawList();
            ImVec2 p = ImGui::GetWindowPos();

            // Vertikaler blauer Balken links neben Titel + Subtitle
            d->AddRectFilled(ImVec2(p.x + 14.f, p.y + 20.f),
                             ImVec2(p.x + 17.5f, p.y + 52.f),
                             C(12, 96, 255, 255), 2.f);

            ImGui::SetCursorPos(ImVec2(28.f, 17.f));
            ImGui::TextColored(ImVec4(0.95f, 0.96f, 0.99f, 1.0f), "%s", title);

            ImGui::SetCursorPos(ImVec2(28.f, 36.f));
            ImGui::TextColored(ImVec4(0.45f, 0.50f, 0.59f, 1.0f), "%s", subtitle);

            ImGui::SetCursorPos(ImVec2(24.f, 74.f));
            ImGui::BeginGroup();
            if (content) content();
            ImGui::EndGroup();
        }
        ImGui::EndChild();
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
    }

    inline void Render(void(*leftPanel)() = nullptr, void(*rightPanel)() = nullptr, void(*bottomPanel)() = nullptr) {
        ImGui::SetNextWindowSize(ImVec2(1140.f, 680.f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSizeConstraints(ImVec2(960.f, 620.f), ImVec2(1800.f, 1200.f));

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 18.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.f, 18.f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.f, 8.f));

        ImGui::PushStyleColor(ImGuiCol_WindowBg, C(4, 6, 10, 246));
        ImGui::PushStyleColor(ImGuiCol_Border, C(20, 25, 36, 255));
        ImGui::PushStyleColor(ImGuiCol_Text, C(236, 241, 250, 255));
        ImGui::PushStyleColor(ImGuiCol_TextDisabled, C(120, 130, 148, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, C(16, 20, 29, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, C(24, 31, 46, 255));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, C(12, 96, 255, 255));

        if (!ImGui::Begin("SHAX###SocialUtopiaCreator", nullptr,
                          ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse)) {
            ImGui::End();
            ImGui::PopStyleColor(7);
            ImGui::PopStyleVar(4);
            return;
        }

        ImDrawList* draw = ImGui::GetWindowDrawList();
        ImVec2 wp = ImGui::GetWindowPos();
        ImVec2 ws = ImGui::GetWindowSize();
        draw->AddRect(wp, ImVec2(wp.x + ws.x, wp.y + ws.y), C(22, 28, 40, 255), 18.f, 0, 1.f);

        // Header: SH/AX links, 4 Tabs mittig, 3 Buttons rechts
        DrawShaxLogo(draw, ImVec2(wp.x + 24.f, wp.y + 16.f));

        const float headerY = 20.f;
        const float navStartX = 156.f;
        const float rightW = (44.f * 3.f) + (8.f * 2.f) + 20.f;
        const float navAvailW = ws.x - navStartX - rightW - 22.f;
        const float tabGap = 12.f;
        const float tabW = std::max(115.f, (navAvailW - tabGap * 3.f) / 4.f);
        const float tabH = 44.f;

        const IconType topIcons[4] = { IconType::Crosshair, IconType::Eye, IconType::Wrench, IconType::Users };
        for (int i = 0; i < 4; ++i) {
            ImGui::SetCursorPos(ImVec2(navStartX + i * (tabW + tabGap), headerY));
            char idBuf[32];
            std::snprintf(idBuf, sizeof(idBuf), "##top_tab_%d", i);
            if (PillNavButton(idBuf, topTabs[i], topIcons[i], topTab == i, ImVec2(tabW, tabH))) {
                topTab = i;
            }
        }

        float utilX = ws.x - 22.f - (44.f * 3.f + 16.f);
        ImGui::SetCursorPos(ImVec2(utilX, headerY));
        if (PillNavButton("##btn_dc", "", IconType::Discord, socialOpen, ImVec2(44.f, tabH), true)) socialOpen = !socialOpen;
        ImGui::SetCursorPos(ImVec2(utilX + 52.f, headerY));
        if (PillNavButton("##btn_yt", "", IconType::YouTube, false, ImVec2(44.f, tabH), true)) {}
        ImGui::SetCursorPos(ImVec2(utilX + 104.f, headerY));
        if (PillNavButton("##btn_set", "", IconType::Gear, settingsOpen, ImVec2(44.f, tabH), true)) settingsOpen = !settingsOpen;

        // Zwei-Spalten Cards ohne sichtbare Trennlinie dazwischen
        ImGui::SetCursorPos(ImVec2(20.f, 84.f));
        float availW = ws.x - 40.f;
        float colGap = 12.f;
        float colW = (availW - colGap) * 0.5f;
        float panelH = ws.y - 84.f - 82.f;
        if (panelH < 240.f) panelH = 240.f;

        const char* leftTitle  = topTab == 0 ? "Trigger" : topTab == 1 ? "Visuals" : topTab == 2 ? "Misc" : "Social";
        const char* leftSub    = topTab == 0 ? "Trigger Configuration" : topTab == 1 ? "Visual Configuration" : topTab == 2 ? "General Configuration" : "Social Configuration";
        const char* rightTitle = topTab == 0 ? "Filters" : topTab == 1 ? "Display" : topTab == 2 ? "Options" : "Filters";
        const char* rightSub   = topTab == 0 ? "Ignore" : topTab == 1 ? "Overlay & Visibility" : topTab == 2 ? "Behavior" : "Privacy & Ignore";

        Card("##social_left", leftTitle, leftSub, ImVec2(colW, panelH), leftPanel);
        ImGui::SameLine(0.f, colGap);
        Card("##social_right", rightTitle, rightSub, ImVec2(colW, panelH), rightPanel);

        // Bottom-Dock + ALT + T | 🔍 Open Search
        const float dockW = 568.f;
        const float dockH = 50.f;
        const float dockY = ws.y - 66.f;
        const float dockX = (ws.x - dockW) * 0.5f - 42.f;

        ImGui::SetCursorPos(ImVec2(dockX, dockY));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, C(7, 9, 14, 248));
        ImGui::PushStyleColor(ImGuiCol_Border, C(18, 22, 32, 230));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 12.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.f, 6.f));

        if (ImGui::BeginChild("##social_dock", ImVec2(dockW, dockH), true, ImGuiWindowFlags_NoScrollbar)) {
            const IconType dockIcons[8] = {
                IconType::Crosshair, IconType::Movement, IconType::Grid, IconType::PlayerAdd,
                IconType::Save, IconType::DocCheck, IconType::Gear, IconType::Shield
            };

            for (int i = 0; i < 8; ++i) {
                if (i > 0) ImGui::SameLine(0.f, 5.f);
                bool active = (bottomTab == i);
                float btnW = active ? 132.f : 56.f;
                char dockId[32];
                std::snprintf(dockId, sizeof(dockId), "##dock_%d", i);
                if (PillNavButton(dockId, bottomTabs[i], dockIcons[i], active, ImVec2(btnW, 38.f), !active)) {
                    bottomTab = i;
                }
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(2);

        float hintX = dockX + dockW + 22.f;
        float hintY = dockY + (dockH - ImGui::GetTextLineHeight()) * 0.5f;
        ImGui::SetCursorPos(ImVec2(hintX, hintY));
        ImGui::TextColored(ImVec4(0.55f, 0.60f, 0.68f, 1.0f), "ALT + T");
        ImGui::SameLine(0.f, 7.f);
        ImGui::TextColored(ImVec4(0.20f, 0.24f, 0.32f, 1.0f), "|");
        ImGui::SameLine(0.f, 8.f);

        ImVec2 sIcon = ImGui::GetCursorScreenPos();
        DrawVectorIcon(draw, IconType::Search,
                       ImVec2(sIcon.x + 6.f, sIcon.y + ImGui::GetTextLineHeight() * 0.52f),
                       5.5f, C(155, 165, 182, 255));
        ImGui::Dummy(ImVec2(14.f, ImGui::GetTextLineHeight()));
        ImGui::SameLine(0.f, 4.f);
        ImGui::TextColored(ImVec4(0.68f, 0.73f, 0.82f, 1.0f), "Open Search");

        if (bottomPanel) bottomPanel();

        ImGui::End();
        ImGui::PopStyleColor(7);
        ImGui::PopStyleVar(4);
    }

} // namespace ContentCreator
} // namespace ShaxLayouts
