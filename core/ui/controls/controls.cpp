#include "controls.h"

void Controls::CheckBox::Draw(Vector2D Position, const std::string& label, bool& value)
{
    Vector2D boxSize(9,8);

    ImVec2 mousePos = ImGui::GetIO().MousePos;

    Vector2D textPos(Position.x + boxSize.x + 8, Position.y - 3);
    Vector2D textSize(Draw::Text::GetTextWidth(ImGui::GetFont(), label.c_str()), Draw::Text::GetTextHeight(ImGui::GetFont(), label.c_str()));

    bool hoverBox = mousePos.x >= Position.x && mousePos.x <= Position.x + boxSize.x && mousePos.y >= Position.y && mousePos.y <= Position.y + boxSize.y;

    bool hoverText = mousePos.x >= textPos.x && mousePos.x <= textPos.x + textSize.x && mousePos.y >= textPos.y && mousePos.y <= textPos.y + textSize.y;

    bool hovered = hoverBox || hoverText;

    Colors textColor = hovered ? Colors(255, 255, 255, 255) : Colors(160, 160, 160, 150);

    Draw::Rect::Draw(Position, boxSize, Colors(60, 60, 60, 255));

    Draw::Text::Draw(ImGui::GetFont(), textPos, label.c_str(), textColor, false);

    if (hovered && ImGui::IsMouseClicked(0) && !InputManager::IsInputBlocked(""))
        value = !value;

    if (value)
    {
        Draw::Rect::Fill(Vector2D(Position.x + 1, Position.y + 1), Vector2D(boxSize.x - 2, boxSize.y - 2), Colors(87, 121, 153, 255));
    }
}

void Controls::Slider::Draw(const std::string& id, Vector2D Position, int& value, int min, int max, bool shouldHide)
{
    if (shouldHide) return;

    int bs = 14, sp = 4, w = 121, h = 11;

    Vector2D minusPos = Position;
    Vector2D sliderPos(Position.x + float(bs + sp), Position.y);
    Vector2D plusPos(sliderPos.x + float(w + sp), Position.y);

    ImVec2 m = ImGui::GetIO().MousePos;

    if (ImGui::IsMouseHoveringRect(ImVec2(float(minusPos.x), float(minusPos.y)), ImVec2(float(minusPos.x + bs), float(minusPos.y + h))) &&
        ImGui::IsMouseClicked(0) && !InputManager::IsInputBlocked(""))
        value = max(value - 1, min);


    Colors buttonColor = ImGui::IsMouseHoveringRect(ImVec2(float(plusPos.x), float(plusPos.y)), ImVec2(float(plusPos.x + bs), float(plusPos.y + h))) ? Colors(255, 255, 255, 255) : Colors(160, 160, 160, 150);
    Colors minusColor = ImGui::IsMouseHoveringRect(ImVec2(float(minusPos.x), float(minusPos.y)), ImVec2(float(minusPos.x + bs), float(minusPos.y + h))) ? Colors(255, 255, 255, 255) : Colors(160, 160, 160, 150);

    Draw::Text::Draw(ImGui::GetFont(), Vector2D(minusPos.x + bs / 2.f, minusPos.y + h / 2.f), "-", minusColor, true);

    Draw::Rect::Draw(sliderPos, Vector2D(float(w), float(h)), Colors(60, 60, 60, 255));
    bool hovered = ImGui::IsMouseHoveringRect(ImVec2(float(sliderPos.x), float(sliderPos.y)), ImVec2(float(sliderPos.x + w), float(sliderPos.y + h)));

    static std::unordered_map<std::string, bool> sliding, clicked;

    if (hovered && ImGui::IsMouseClicked(0) && !InputManager::IsInputBlocked(""))
        clicked[id] = true;

    sliding[id] = ImGui::IsMouseDown(0) && clicked[id];

    if (!ImGui::IsMouseDown(0))
        clicked[id] = sliding[id] = false;

    if (sliding[id])
    {
        float rel = std::clamp(m.x - sliderPos.x - 1.f, 0.f, float(w - 2));
        value = int(std::round(min + (rel / float(w - 2)) * (max - min)));
        value = std::clamp(value, min, max);
        UI::IsDragging = false;
    }

    float pct = std::clamp(float(value - min) / float(max - min), 0.f, 1.f);
    Draw::Rect::Fill(Vector2D(sliderPos.x + 1.f, sliderPos.y + 1.f),Vector2D(pct * float(w - 2), float(h - 2)),Colors(87, 121, 153, 255));

    Draw::Text::Outline(ImGui::GetFont(), Vector2D(sliderPos.x + w / 2.f, sliderPos.y + h / 2.f),std::to_string(value).c_str(), sliding[id] ? Colors::White(255) : Colors(160, 160, 160, 150), Colors::Black(255), true);

    if (ImGui::IsMouseHoveringRect(ImVec2(float(plusPos.x), float(plusPos.y)), ImVec2(float(plusPos.x + bs), float(plusPos.y + h))) &&
        ImGui::IsMouseClicked(0) && !InputManager::IsInputBlocked(""))
        value = min(value + 1, max);

    Draw::Text::Draw(ImGui::GetFont(), Vector2D(plusPos.x + bs / 2.f, plusPos.y + h / 2.f), "+", buttonColor, true);
}
