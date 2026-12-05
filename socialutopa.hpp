#pragma once
// SHAX / @socialutopia — 1:1 Creator UI Layout (Custom ImDrawList Rendering)
// Compile locally. GitHub JSON is runtime configuration; remote C++ is never executed.
#include <imgui.h>
#include <imgui_internal.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace ShaxLayouts {
namespace ContentCreator {

    // State & Navigation (1:1 Struktur beibehalten)
    inline int topTab = 3;      // Default: Social (wie im Screenshot)
    inline int bottomTab = 0;   // Default: Aimbot (wie im Screenshot)
    inline bool socialOpen = false;
    inline bool settingsOpen = false;
    inline bool searchOpen = false;

    inline const char* topTabs[] = { "Combat", "Visuals", "Misc", "Social" };
    inline const char* bottomTabs[] = {
        "Aimbot", "Movement", "World", "Players",
        "Config", "Loadout", "Settings", "Protection"
    };

    // Farbpalette exakt abgestimmt auf das Referenzbild
    inline ImU32 C(int r, int g, int b, int a = 255) { return IM_COL32(r, g, b, a); }

    namespace Palette {
        inline ImU32 WindowBg()      { return C(4, 6, 10, 248); }
        inline ImU32 WindowBorder()  { return C(24, 30, 44, 255); }
        inline ImU32 CardBg()        { return C(8, 10, 15, 242); }
        inline ImU32 CardBorder()    { return C(22, 27, 39, 230); }
        inline ImU32 PillBg()        { return C(10, 13, 19, 235); }
        inline ImU32 PillHover()     { return C(16, 21, 32, 245); }
        inline ImU32 PillBorder()    { return C(26, 33, 48, 220); }
        inline ImU32 AccentBlue()    { return C(10, 92, 255, 255); }
        inline ImU32 AccentBlueTop() { return C(22, 118, 255, 255); }
        inline ImU32 AccentBlueBot() { return C(0, 66, 215, 255); }
        inline ImU32 AccentGlow()    { return C(10, 92, 255, 42); }
        inline ImU32 TextPrimary()   { return C(240, 244, 252, 255); }
        inline ImU32 TextMuted()     { return C(132, 142, 162, 255); }
        inline ImU32 TrackOff()      { return C(22, 26, 36, 255); }
    }

    // -------------------------------------------------------------------------
    // Vektor-Icons (saubere ImDrawList-Icons statt rohem ASCII-Text)
    // -------------------------------------------------------------------------
    enum class IconType {
        Crosshair, Eye, Wrench, Users,
        Discord, YouTube, Gear,
        Movement, Grid, PlayerAdd, Save, Loadout, Shield, Search
    };

    inline void DrawVectorIcon(ImDrawList* d, IconType type, ImVec2 center, float r, ImU32 col) {
        const float t = 1.6f;
        switch (type) {
            case IconType::Crosshair: {
                d->AddCircle(center, r * 0.68f, col, 24, t);
                d->AddCircleFilled(center, r * 0.16f, col, 12);
                d->AddLine(ImVec2(center.x - r, center.y), ImVec2(center.x - r * 0.38f, center.y), col, t);
                d->AddLine(ImVec2(center.x + r * 0.38f, center.y), ImVec2(center.x + r, center.y), col, t);
                d->AddLine(ImVec2(center.x, center.y - r), ImVec2(center.x, center.y - r * 0.38f), col, t);
                d->AddLine(ImVec2(center.x, center.y + r * 0.38f), ImVec2(center.x, center.y + r), col, t);
                break;
            }
            case IconType::Eye: {
                ImVec2 p0(center.x - r, center.y), p1(center.x + r, center.y);
                d->AddBezierQuadratic(p0, ImVec2(center.x, center.y - r * 0.95f), p1, col, t);
                d->AddBezierQuadratic(p0, ImVec2(center.x, center.y + r * 0.95f), p1, col, t);
                d->AddCircle(center, r * 0.34f, col, 18, t);
                break;
            }
            case IconType::Wrench: {
                d->AddLine(ImVec2(center.x - r * 0.65f, center.y + r * 0.65f),
                           ImVec2(center.x + r * 0.35f, center.y - r * 0.35f), col, t + 0.5f);
                d->AddCircle(ImVec2(center.x + r * 0.45f, center.y - r * 0.45f), r * 0.42f, col, 16, t);
                break;
            }
            case IconType::Users: {
                d->AddCircleFilled(ImVec2(center.x - r * 0.25f, center.y - r * 0.28f), r * 0.28f, col, 16);
                d->AddCircleFilled(ImVec2(center.x + r * 0.38f, center.y - r * 0.22f), r * 0.22f, col, 16);
                d->AddRectFilled(ImVec2(center.x - r * 0.72f, center.y + r * 0.14f),
                                 ImVec2(center.x + r * 0.22f, center.y + r * 0.68f), col, r * 0.28f);
                d->AddRectFilled(ImVec2(center.x + r * 0.12f, center.y + r * 0.20f),
                                 ImVec2(center.x + r * 0.78f, center.y + r * 0.64f), col, r * 0.24f);
                break;
            }
            case IconType::Discord: {
                d->AddRectFilled(ImVec2(center.x - r * 0.85f, center.y - r * 0.55f),
                                 ImVec2(center.x + r * 0.85f, center.y + r * 0.55f), col, r * 0.42f);
                ImU32 eyeCol = C(10, 13, 19, 255);
                d->AddCircleFilled(ImVec2(center.x - r * 0.32f, center.y - r * 0.04f), r * 0.18f, eyeCol, 12);
                d->AddCircleFilled(ImVec2(center.x + r * 0.32f, center.y - r * 0.04f), r * 0.18f, eyeCol, 12);
                break;
            }
            case IconType::YouTube: {
                d->AddRectFilled(ImVec2(center.x - r * 0.90f, center.y - r * 0.62f),
                                 ImVec2(center.x + r * 0.90f, center.y + r * 0.62f), col, r * 0.30f);
                ImU32 playCol = C(10, 13, 19, 255);
                d->AddTriangleFilled(
                    ImVec2(center.x - r * 0.22f, center.y - r * 0.30f),
                    ImVec2(center.x - r * 0.22f, center.y + r * 0.30f),
                    ImVec2(center.x + r * 0.34f, center.y), playCol);
                break;
            }
            case IconType::Gear: {
                d->AddCircle(center, r * 0.55f, col, 20, t);
                d->AddCircle(center, r * 0.22f, col, 14, t);
                for (int i = 0; i < 8; ++i) {
                    float a = i * 3.1415926f * 0.25f;
                    d->AddLine(
                        ImVec2(center.x + std::cos(a) * r * 0.58f, center.y + std::sin(a) * r * 0.58f),
                        ImVec2(center.x + std::cos(a) * r * 0.85f, center.y + std::sin(a) * r * 0.85f),
                        col, t);
                }
                break;
            }
            case IconType::Movement: {
                d->AddCircle(ImVec2(center.x, center.y - r * 0.55f), r * 0.24f, col, 14, t);
                d->AddLine(ImVec2(center.x, center.y - r * 0.28f), ImVec2(center.x, center.y + r * 0.25f), col, t);
                d->AddLine(ImVec2(center.x - r * 0.55f, center.y - r * 0.05f), ImVec2(center.x + r * 0.55f, center.y - r * 0.05f), col, t);
                d->AddLine(ImVec2(center.x, center.y + r * 0.25f), ImVec2(center.x - r * 0.40f, center.y + r * 0.78f), col, t);
                d->AddLine(ImVec2(center.x, center.y + r * 0.25f), ImVec2(center.x + r * 0.40f, center.y + r * 0.78f), col, t);
                break;
            }
            case IconType::Grid: {
                for (int gx = -1; gx <= 1; ++gx) {
                    for (int gy = -1; gy <= 1; ++gy) {
                        d->AddCircleFilled(ImVec2(center.x + gx * r * 0.48f, center.y + gy * r * 0.48f), r * 0.14f, col, 10);
                    }
                }
                break;
            }
            case IconType::PlayerAdd: {
                d->AddCircle(ImVec2(center.x - r * 0.15f, center.y - r * 0.30f), r * 0.28f, col, 16, t);
                d->AddBezierQuadratic(
                    ImVec2(center.x - r * 0.65f, center.y + r * 0.62f),
                    ImVec2(center.x - r * 0.15f, center.y + r * 0.05f),
                    ImVec2(center.x + r * 0.35f, center.y + r * 0.62f), col, t);
                d->AddLine(ImVec2(center.x + r * 0.58f, center.y + r * 0.10f), ImVec2(center.x + r * 0.58f, center.y + r * 0.56f), col, t);
                d->AddLine(ImVec2(center.x + r * 0.35f, center.y + r * 0.33f), ImVec2(center.x + r * 0.81f, center.y + r * 0.33f), col, t);
                break;
            }
            case IconType::Save: {
                d->AddRect(ImVec2(center.x - r * 0.68f, center.y - r * 0.68f),
                           ImVec2(center.x + r * 0.68f, center.y + r * 0.68f), col, 2.5f, 0, t);
                d->AddRectFilled(ImVec2(center.x - r * 0.36f, center.y - r * 0.68f),
                                 ImVec2(center.x + r * 0.26f, center.y - r * 0.16f), col, 1.f);
                d->AddRect(ImVec2(center.x - r * 0.36f, center.y + r * 0.12f),
                           ImVec2(center.x + r * 0.36f, center.y + r * 0.68f), col, 1.f, 0, t);
                break;
            }
            case IconType::Loadout: {
                d->AddRect(ImVec2(center.x - r * 0.56f, center.y - r * 0.72f),
                           ImVec2(center.x + r * 0.56f, center.y + r * 0.72f), col, 2.5f, 0, t);
                d->AddLine(ImVec2(center.x - r * 0.28f, center.y - r * 0.22f), ImVec2(center.x + r * 0.28f, center.y - r * 0.22f), col, t);
                d->AddLine(ImVec2(center.x - r * 0.28f, center.y + r * 0.18f), ImVec2(center.x + r * 0.18f, center.y + r * 0.18f), col, t);
                break;
            }
            case IconType::Shield: {
                ImVec2 pts[5] = {
                    ImVec2(center.x, center.y - r * 0.78f),
                    ImVec2(center.x + r * 0.66f, center.y - r * 0.44f),
                    ImVec2(center.x + r * 0.52f, center.y + r * 0.32f),
                    ImVec2(center.x, center.y + r * 0.80f),
                    ImVec2(center.x - r * 0.52f, center.y + r * 0.32f)
                };
                ImVec2 pts6[6] = { pts[0], pts[1], pts[2], pts[3], pts[4], ImVec2(center.x - r * 0.66f, center.y - r * 0.44f) };
                d->AddPolyline(pts6, 6, col, ImDrawFlags_Closed, t);
                break;
            }
            case IconType::Search: {
                d->AddCircle(ImVec2(center.x - r * 0.18f, center.y - r * 0.18f), r * 0.52f, col, 18, t);
                d->AddLine(ImVec2(center.x + r * 0.20f, center.y + r * 0.20f),
                           ImVec2(center.x + r * 0.72f, center.y + r * 0.72f), col, t + 0.3f);
                break;
            }
        }
    }

    // -------------------------------------------------------------------------
    // Gestapeltes SH / AX Brand-Logo oben links (1:1 wie im Screenshot)
    // -------------------------------------------------------------------------
    inline void DrawShaxLogo(ImDrawList* d, ImVec2 pos) {
        const float scale = 1.45f;
        ImFont* font = ImGui::GetFont();
        float fontSize = ImGui::GetFontSize() * scale;

        // "SH" oben in leuchtendem Royal-Blau mit leichtem Glow
        d->AddText(font, fontSize + 1.f, ImVec2(pos.x - 1.f, pos.y), C(10, 92, 255, 70), "SH");
        d->AddText(font, fontSize, pos, C(16, 108, 255, 255), "SH");
        d->AddText(font, fontSize, ImVec2(pos.x + 1.0f, pos.y), C(16, 108, 255, 255), "SH"); // Faux-Bold

        // "AX" direkt darunter in strahlendem Weiß
        ImVec2 axPos(pos.x + 1.f, pos.y + fontSize * 0.82f);
        d->AddText(font, fontSize, axPos, C(245, 248, 255, 255), "AX");
        d->AddText(font, fontSize, ImVec2(axPos.x + 1.0f, axPos.y), C(245, 248, 255, 255), "AX");

        // Dezentes Creator-Badge darunter
        d->AddText(font, ImGui::GetFontSize() * 0.76f, ImVec2(pos.x, axPos.y + fontSize * 0.92f),
                   Palette::TextMuted(), "@socialutopia");
    }

    // -------------------------------------------------------------------------
    // Pill-Navigationsbutton mit Gradient, Glow & Vektor-Icon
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
        const float rounding = 13.f;

        if (active) {
            // Subtiler Outer-Glow um den aktiven Tab
            d->AddRectFilled(ImVec2(bb.Min.x - 2.f, bb.Min.y - 2.f),
                             ImVec2(bb.Max.x + 2.f, bb.Max.y + 2.f),
                             Palette::AccentGlow(), rounding + 2.f);
            // Vertikaler Blau-Verlauf wie im Screenshot
            d->AddRectFilledMultiColor(bb.Min, bb.Max,
                                       Palette::AccentBlueTop(), Palette::AccentBlueTop(),
                                       Palette::AccentBlueBot(), Palette::AccentBlueBot());
            // Abgerundete Ecken sauber maskieren / Border darüberlegen
            d->AddRect(bb.Min, bb.Max, C(65, 148, 255, 210), rounding, 0, 1.2f);
        } else {
            ImU32 bg = hovered ? Palette::PillHover() : Palette::PillBg();
            d->AddRectFilled(bb.Min, bb.Max, bg, rounding);
            d->AddRect(bb.Min, bb.Max, hovered ? C(44, 56, 82, 240) : Palette::PillBorder(), rounding, 0, 1.0f);
        }

        ImU32 contentCol = active ? C(255, 255, 255, 255) : (hovered ? Palette::TextPrimary() : C(188, 198, 218, 255));
        ImU32 iconCol    = active ? C(255, 255, 255, 255) : Palette::AccentBlue();

        if (iconOnly) {
            DrawVectorIcon(d, icon, bb.GetCenter(), 8.5f, active ? C(255, 255, 255, 255) : C(175, 185, 205, 255));
        } else {
            ImVec2 textSz = ImGui::CalcTextSize(label);
            const float iconRadius = 7.5f;
            const float spacing = 10.f;
            float totalW = (iconRadius * 2.f) + spacing + textSz.x;
            float startX = bb.Min.x + (size.x - totalW) * 0.5f;
            ImVec2 iconCenter(startX + iconRadius, bb.GetCenter().y);
            DrawVectorIcon(d, icon, iconCenter, iconRadius, iconCol);
            d->AddText(ImVec2(startX + (iconRadius * 2.f) + spacing, bb.GetCenter().y - textSz.y * 0.5f),
                       contentCol, label);
        }

        return pressed;
    }

    // -------------------------------------------------------------------------
    // Custom Toggle Switch & Slider Controls (passend zum Referenz-UI)
    // -------------------------------------------------------------------------
    inline bool ToggleSwitch(const char* label, bool* v) {
        ImGuiWindow* win = ImGui::GetCurrentWindow();
        if (win->SkipItems) return false;

        ImDrawList* d = ImGui::GetWindowDrawList();
        float availW = ImGui::GetContentRegionAvail().x;
        float rowH = 34.f;
        ImVec2 pos = win->DC.CursorPos;
        ImRect bb(pos, ImVec2(pos.x + availW, pos.y + rowH));

        ImGuiID id = win->GetID(label);
        ImGui::ItemSize(ImVec2(availW, rowH));
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered = false, held = false;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);
        if (pressed) *v = !(*v);

        d->AddText(ImVec2(pos.x, pos.y + (rowH - ImGui::GetTextLineHeight()) * 0.5f),
                   hovered ? C(255, 255, 255, 255) : Palette::TextPrimary(), label);

        const float swW = 42.f, swH = 22.f;
        ImVec2 swMin(bb.Max.x - swW, pos.y + (rowH - swH) * 0.5f);
        ImVec2 swMax(bb.Max.x, swMin.y + swH);

        d->AddRectFilled(swMin, swMax, *v ? Palette::AccentBlue() : Palette::TrackOff(), swH * 0.5f);
        d->AddRect(swMin, swMax, *v ? C(58, 140, 255, 220) : C(36, 43, 58, 220), swH * 0.5f, 0, 1.f);

        float knobR = 7.5f;
        float knobX = *v ? (swMax.x - knobR - 3.5f) : (swMin.x + knobR + 3.5f);
        d->AddCircleFilled(ImVec2(knobX, (swMin.y + swMax.y) * 0.5f), knobR,
                           *v ? C(8, 12, 22, 255) : C(155, 165, 185, 255), 20);
        return pressed;
    }

    inline bool StyledSlider(const char* label, float* v, float v_min, float v_max, const char* fmt = "%.1f") {
        ImGui::PushID(label);
        float availW = ImGui::GetContentRegionAvail().x;
        ImGui::TextColored(ImVec4(0.94f, 0.96f, 0.99f, 1.f), "%s", label);

        char valBuf[32];
        std::snprintf(valBuf, sizeof(valBuf), fmt, *v);
        ImVec2 valSz = ImGui::CalcTextSize(valBuf);
        ImGui::SameLine(availW - valSz.x - 14.f);

        ImDrawList* d = ImGui::GetWindowDrawList();
        ImVec2 badgePos = ImGui::GetCursorScreenPos();
        d->AddRectFilled(ImVec2(badgePos.x - 7.f, badgePos.y - 2.f),
                         ImVec2(badgePos.x + valSz.x + 7.f, badgePos.y + valSz.y + 3.f),
                         C(15, 19, 28, 255), 6.f);
        d->AddRect(ImVec2(badgePos.x - 7.f, badgePos.y - 2.f),
                   ImVec2(badgePos.x + valSz.x + 7.f, badgePos.y + valSz.y + 3.f),
                   C(32, 40, 56, 255), 6.f);
        ImGui::TextUnformatted(valBuf);

        ImGui::Spacing();
        ImVec2 sliderPos = ImGui::GetCursorScreenPos();
        float sliderW = availW;
        ImGui::InvisibleButton("##track", ImVec2(sliderW, 18.f));
        if (ImGui::IsItemActive()) {
            float t = std::clamp((ImGui::GetIO().MousePos.x - sliderPos.x) / sliderW, 0.f, 1.f);
            *v = v_min + t * (v_max - v_min);
        }

        float norm = std::clamp((*v - v_min) / (v_max - v_min), 0.f, 1.f);
        float cy = sliderPos.y + 9.f;
        d->AddRectFilled(ImVec2(sliderPos.x, cy - 2.5f), ImVec2(sliderPos.x + sliderW, cy + 2.5f), Palette::TrackOff(), 2.5f);
        d->AddRectFilled(ImVec2(sliderPos.x, cy - 2.5f), ImVec2(sliderPos.x + sliderW * norm, cy + 2.5f), Palette::AccentBlue(), 2.5f);
        d->AddCircleFilled(ImVec2(sliderPos.x + sliderW * norm, cy), 6.5f, Palette::AccentBlueTop(), 20);

        ImGui::Spacing();
        ImGui::PopID();
        return ImGui::IsItemActive();
    }

    // -------------------------------------------------------------------------
    // Feature-Card (Links / Rechts) mit blauem Akzentbalken
    // -------------------------------------------------------------------------
    inline void Card(const char* id, const char* title, const char* subtitle, ImVec2 size, void(*content)()) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, Palette::CardBg());
        ImGui::PushStyleColor(ImGuiCol_Border, Palette::CardBorder());
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 14.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(22.f, 18.f));

        if (ImGui::BeginChild(id, size, true, ImGuiWindowFlags_NoScrollbar)) {
            ImDrawList* d = ImGui::GetWindowDrawList();
            ImVec2 p = ImGui::GetWindowPos();

            // Vertikaler blauer Akzentstrich links neben dem Titel (1:1 Referenz)
            d->AddRectFilled(ImVec2(p.x + 14.f, p.y + 20.f),
                             ImVec2(p.x + 17.5f, p.y + 56.f),
                             Palette::AccentBlue(), 2.f);

            ImGui::SetCursorPos(ImVec2(28.f, 17.f));
            ImGui::TextColored(ImVec4(0.96f, 0.97f, 1.0f, 1.0f), "%s", title);

            ImGui::SetCursorPos(ImVec2(28.f, 38.f));
            ImGui::TextColored(ImVec4(0.52f, 0.56f, 0.65f, 1.0f), "%s", subtitle);

            ImGui::SetCursorPos(ImVec2(22.f, 76.f));
            ImGui::BeginGroup();
            if (content) content();
            ImGui::EndGroup();
        }
        ImGui::EndChild();
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(2);
    }

    // -------------------------------------------------------------------------
    // Haupt-Render-Funktion (1:1 Layout-Struktur)
    // -------------------------------------------------------------------------
    inline void Render(void(*leftPanel)() = nullptr, void(*rightPanel)() = nullptr, void(*bottomPanel)() = nullptr) {
        ImGui::SetNextWindowSize(ImVec2(1180.f, 720.f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSizeConstraints(ImVec2(980.f, 640.f), ImVec2(1800.f, 1200.f));

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 20.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24.f, 20.f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10.f, 10.f));

        ImGui::PushStyleColor(ImGuiCol_WindowBg, Palette::WindowBg());
        ImGui::PushStyleColor(ImGuiCol_Border, Palette::WindowBorder());
        ImGui::PushStyleColor(ImGuiCol_Text, Palette::TextPrimary());
        ImGui::PushStyleColor(ImGuiCol_TextDisabled, Palette::TextMuted());
        ImGui::PushStyleColor(ImGuiCol_FrameBg, C(16, 20, 29, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, C(24, 31, 46, 255));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, Palette::AccentBlue());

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
        draw->AddRect(wp, ImVec2(wp.x + ws.x, wp.y + ws.y), Palette::WindowBorder(), 20.f, 0, 1.2f);

        // 1. HEADER: SH/AX Brand links + 4 Top-Tabs mittig + 3 Action-Buttons rechts
        DrawShaxLogo(draw, ImVec2(wp.x + 28.f, wp.y + 16.f));

        const float headerY = 22.f;
        const float navStartX = 152.f;
        const float rightControlsW = (46.f * 3.f) + (8.f * 2.f) + 18.f;
        const float navAvailW = ws.x - navStartX - rightControlsW - 24.f;
        const float tabGap = 12.f;
        const float tabW = std::max(120.f, (navAvailW - tabGap * 3.f) / 4.f);
        const float tabH = 46.f;

        const IconType topIcons[4] = {
            IconType::Crosshair, IconType::Eye, IconType::Wrench, IconType::Users
        };

        for (int i = 0; i < 4; ++i) {
            ImGui::SetCursorPos(ImVec2(navStartX + i * (tabW + tabGap), headerY));
            char idBuf[32];
            std::snprintf(idBuf, sizeof(idBuf), "##top_tab_%d", i);
            if (PillNavButton(idBuf, topTabs[i], topIcons[i], topTab == i, ImVec2(tabW, tabH))) {
                topTab = i;
            }
        }

        // Rechte Utility-Buttons: Discord, YouTube, Settings
        float utilX = ws.x - 24.f - (46.f * 3.f + 16.f);
        ImGui::SetCursorPos(ImVec2(utilX, headerY));
        if (PillNavButton("##btn_dc", "", IconType::Discord, socialOpen, ImVec2(46.f, tabH), true)) {
            socialOpen = !socialOpen;
        }
        ImGui::SetCursorPos(ImVec2(utilX + 54.f, headerY));
        if (PillNavButton("##btn_yt", "", IconType::YouTube, false, ImVec2(46.f, tabH), true)) {
            // Creator YouTube Trigger
        }
        ImGui::SetCursorPos(ImVec2(utilX + 108.f, headerY));
        if (PillNavButton("##btn_set", "", IconType::Gear, settingsOpen, ImVec2(46.f, tabH), true)) {
            settingsOpen = !settingsOpen;
        }

        // Subtile Trennlinie unter dem Header
        draw->AddLine(ImVec2(wp.x + 24.f, wp.y + 84.f),
                      ImVec2(wp.x + ws.x - 24.f, wp.y + 84.f),
                      C(20, 25, 36, 255), 1.0f);

        // 2. ZWEI-SPALTEN HAUPTFLÄCHE (Cards links & rechts)
        ImGui::SetCursorPos(ImVec2(24.f, 98.f));
        float availW = ws.x - 48.f;
        float colGap = 18.f;
        float colW = (availW - colGap) * 0.5f;
        float panelH = ws.y - 98.f - 86.f;
        if (panelH < 260.f) panelH = 260.f;

        const char* leftTitle  = topTab == 0 ? "Trigger" : topTab == 1 ? "Visuals" : topTab == 2 ? "Misc" : "Social";
        const char* leftSub    = topTab == 0 ? "Trigger Configuration" : topTab == 1 ? "Visual Configuration" : topTab == 2 ? "General Configuration" : "Social Configuration";
        const char* rightTitle = topTab == 0 ? "Filters" : topTab == 1 ? "Display" : topTab == 2 ? "Options" : "Filters";
        const char* rightSub   = topTab == 0 ? "Ignore" : topTab == 1 ? "Overlay & Visibility" : topTab == 2 ? "Behavior" : "Privacy & Ignore";

        Card("##social_left", leftTitle, leftSub, ImVec2(colW, panelH), leftPanel);
        ImGui::SameLine(0.f, colGap);
        Card("##social_right", rightTitle, rightSub, ImVec2(colW, panelH), rightPanel);

        // 3. BOTTOM DOCK + HOTKEY / SEARCH HINT (1:1 wie unten im Screenshot)
        const float dockW = 630.f;
        const float dockH = 54.f;
        const float dockY = ws.y - 70.f;
        const float dockX = (ws.x - dockW) * 0.5f - 28.f;

        ImGui::SetCursorPos(ImVec2(dockX, dockY));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, C(7, 9, 14, 248));
        ImGui::PushStyleColor(ImGuiCol_Border, C(24, 30, 44, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 14.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(7.f, 7.f));

        if (ImGui::BeginChild("##social_dock", ImVec2(dockW, dockH), true, ImGuiWindowFlags_NoScrollbar)) {
            const IconType dockIcons[8] = {
                IconType::Crosshair, IconType::Movement, IconType::Grid, IconType::PlayerAdd,
                IconType::Save, IconType::Loadout, IconType::Gear, IconType::Shield
            };

            for (int i = 0; i < 8; ++i) {
                if (i > 0) ImGui::SameLine(0.f, 6.f);
                bool isSelected = (bottomTab == i);
                float btnW = isSelected ? 128.f : 66.f;
                char dockId[32];
                std::snprintf(dockId, sizeof(dockId), "##dock_%d", i);

                if (PillNavButton(dockId, bottomTabs[i], dockIcons[i], isSelected, ImVec2(btnW, 40.f), !isSelected)) {
                    bottomTab = i;
                }
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(2);

        // Rechts neben dem Bottom-Dock: "ALT + T | 🔍 Open Search"
        float hintX = dockX + dockW + 18.f;
        float hintY = dockY + (dockH - ImGui::GetTextLineHeight()) * 0.5f;
        ImGui::SetCursorPos(ImVec2(hintX, hintY));
        ImGui::TextColored(ImVec4(0.55f, 0.60f, 0.70f, 1.0f), "ALT + T");
        ImGui::SameLine(0.f, 6.f);
        ImGui::TextColored(ImVec4(0.22f, 0.26f, 0.35f, 1.0f), "|");
        ImGui::SameLine(0.f, 8.f);

        ImVec2 searchIconPos = ImGui::GetCursorScreenPos();
        DrawVectorIcon(draw, IconType::Search,
                       ImVec2(searchIconPos.x + 6.f, searchIconPos.y + ImGui::GetTextLineHeight() * 0.52f),
                       5.5f, Palette::TextMuted());
        ImGui::Dummy(ImVec2(14.f, ImGui::GetTextLineHeight()));
        ImGui::SameLine(0.f, 4.f);
        ImGui::TextColored(ImVec4(0.65f, 0.70f, 0.78f, 1.0f), "Open Search");

        if (bottomPanel) bottomPanel();

        ImGui::End();
        ImGui::PopStyleColor(7);
        ImGui::PopStyleVar(4);
    }

} // namespace ContentCreator
} // namespace ShaxLayouts
