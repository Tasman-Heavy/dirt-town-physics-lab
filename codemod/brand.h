// Tasman Heavy's branding on Physics Lab's panel: the T mark, the header band and the mark on the diff lock's slip. Drawn
// as shapes with the game's Dear ImGui, so there is no picture file to ship. Colours: the brand kit
// (https://github.com/Tasman-Heavy/core). Include after paper.h.
#pragma once

namespace brand {
constexpr ImU32 kAmber = IM_COL32(245, 180, 0, 255), kCharcoal = IM_COL32(17, 24, 39, 255);
constexpr ImU32 kOffWhite = IM_COL32(243, 244, 246, 255), kMist = IM_COL32(156, 163, 175, 255);

// the split T about c; u = the size of one of its units (it is 140 wide and 112 high). Each half is a bar and a stem,
// both convex and clockwise.
inline void TMark(ImDrawList* dl, ImVec2 c, float u, ImU32 col) {
    const float g = 4;                                    // half the gap between the halves
    const ImVec2 parts[2][4] = {{{g, -58}, {70, -58}, {50, -28}, {g, -28}}, {{g, -30}, {18, -30}, {18, 32}, {g, 53}}};
    for (const auto& part : parts) {
        ImVec2 r[4], l[4];
        for (int i = 0; i < 4; i++) {
            r[i] = ImVec2(c.x + part[i].x * u, c.y + part[i].y * u);
            l[3 - i] = ImVec2(c.x - part[i].x * u, c.y + part[i].y * u);
        }
        dl->AddConvexPolyFilled(r, 4, col);
        dl->AddConvexPolyFilled(l, 4, col);
    }
}

// the badge: the T in the ring of 16 dashes
inline void Badge(ImDrawList* dl, ImVec2 c, float radius) {
    const float step = 6.2831853f / 16, w = radius * 0.15f;
    for (int i = 0; i < 16; i++) {
        dl->PathArcTo(c, radius - w * 0.5f, i * step, (i + 0.62f) * step, 4);
        dl->PathStroke(kAmber, w);
    }
    TMark(dl, ImVec2(c.x, c.y + radius * 0.04f), radius / 118, kAmber);
}

inline void Text(ImDrawList* dl, ImFont* face, float size, float x, float y, ImU32 col, const char* t, bool right = false) {
    paper::Font f(face, size);
    if (right) x -= ImGui::CalcTextSize(t).x;
    dl->AddText(ImVec2(std::floor(x), std::floor(y)), col, t);
}

// the panel's header: a charcoal band with the badge, the names and the page, over a hazard stripe
inline void Header(const char* title, const char* page) {
    const float k = paper::S(), h = std::floor(60 * k), stripe = std::floor(7 * k);
    ImVec2 p = ImGui::GetCursorScreenPos();
    const float full = ImGui::GetContentRegionAvail().x;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 b(p.x + full, p.y + h), e(b.x, b.y + stripe);
    dl->AddRectFilled(p, e, kCharcoal);
    Badge(dl, ImVec2(p.x + 34 * k, p.y + h * 0.5f), 23 * k);
    Text(dl, paper::fBold, paper::kSmall, p.x + 68 * k, p.y + 9 * k, kAmber, "TASMAN HEAVY");
    Text(dl, paper::fBlack, paper::kTitle * 0.85f, p.x + 68 * k, p.y + 26 * k, kOffWhite, title);
    Text(dl, paper::fLabel, paper::kSmall, b.x - 14 * k, p.y + 9 * k, kMist, "TSM-HVY", true);
    char up[32];
    paper::Upper(page, up, sizeof up);
    Text(dl, paper::fBlack, paper::kTitle * 0.85f, b.x - 14 * k, p.y + 26 * k, kAmber, up, true);
    dl->PushClipRect(ImVec2(p.x, b.y), e, true);
    for (float x = p.x - stripe; x < e.x; x += 2 * stripe) {
        const ImVec2 q[4] = {{x + stripe, b.y}, {x + 2 * stripe, b.y}, {x + stripe, e.y}, {x, e.y}};
        dl->AddConvexPolyFilled(q, 4, kAmber);
    }
    dl->PopClipRect();
    ImGui::Dummy(ImVec2(full, h + stripe + 2 * k));
}

// the small line that signs the diff lock's slip
inline void Signature(const char* text) {
    const float k = paper::S(), w = std::floor(15 * k);
    ImVec2 p = ImGui::GetCursorScreenPos();
    TMark(ImGui::GetWindowDrawList(), ImVec2(p.x + w * 0.5f, p.y + 8 * k), w / 140, paper::kMuted);
    ImGui::Dummy(ImVec2(w, 1));
    ImGui::SameLine(0, 6 * k);
    paper::Dim(text);
}
}  // namespace brand
