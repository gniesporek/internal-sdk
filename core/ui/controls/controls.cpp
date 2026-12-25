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

void Controls::Slider::Draw(const std::string& id, Vector2D Position, int& value, int min, int max, bool showCaption,const std::string& caption)
{
    int bs = 14, sp = 4, w = 121, h = 11;

    Vector2D minusPos = Position;
    Vector2D sliderPos(Position.x + float(bs + sp), Position.y);
    Vector2D plusPos(sliderPos.x + float(w + sp), Position.y);
    Vector2D captionPosition(Position.x + 17, Position.y);

    if (showCaption) {
        Draw::Text::Draw(ImGui::GetFont(), captionPosition, caption.c_str(), Colors(160, 160, 160, 150), false);

        sliderPos.y += 14;
        plusPos.y += 14;
        minusPos.y += 14;
    }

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

// paste from my old base https://imgur.com/a/D767ocL
void Controls::Combo::Draw(const std::string& id, Vector2D Position, const std::vector<std::string>& options, std::vector<int>& selectedOptions, bool singleSelect, bool& IsOpened, bool shouldHide, bool displayText, std::string text)
{
    static std::unordered_map<std::string, bool> openMap;
    static std::string g_openComboId = "";

    bool& open = openMap[id];

    ImVec2 mousePos = ImGui::GetIO().MousePos;
    const Vector2D buttonSize(121, 17);
    const int optionHeight = 18;
    const int spacing = 2;
    const int width = 121;

    if (shouldHide)
        return;

    if (displayText)
    {
        Position.y += 12;
    }

    bool buttonHovered =
        mousePos.x >= Position.x && mousePos.x <= Position.x + buttonSize.x &&
        mousePos.y >= Position.y && mousePos.y <= Position.y + buttonSize.y;

    Draw::Rect::Fill(Position, buttonSize, buttonHovered ? Colors(70, 70, 70, 100) : Colors(30, 30, 30, 100));
    Draw::Rect::Draw(Position, buttonSize, Colors(60, 60, 60, 255));

    const char* icon = ICON_FA_CARET_DOWN;

    float iconWidth = Draw::Text::GetTextWidth(Fonts::WidgetsIcon, icon);
    float iconHeight = Draw::Text::GetTextHeight(Fonts::WidgetsIcon, icon);

    Vector2D iconPos(
        Position.x + buttonSize.x - iconWidth - 6,
        Position.y + (buttonSize.y - iconHeight) / 2.0f
    );

    Colors iconColor =
        open ? Colors(255, 255, 255, 255) :
        buttonHovered ? Colors(220, 220, 220, 255) :
        Colors(160, 160, 160, 200);

    const float paddingLeft = 6.0f;
    const float textSpacingFromIcon = 4.0f;

    float textAreaLeft = Position.x + paddingLeft;
    float textAreaRight = iconPos.x - textSpacingFromIcon;
    float textAreaWidth = textAreaRight - textAreaLeft;

    std::string previewText;
    for (size_t i = 0; i < selectedOptions.size(); ++i)
    {
        int idx = selectedOptions[i];
        if (idx >= 0 && idx < options.size())
        {
            if (!previewText.empty())
                previewText += ", ";
            previewText += options[idx];
        }
    }
    if (previewText.empty())
        previewText = "none";

    std::string clippedText = previewText;
    if (Draw::Text::GetTextWidth(ImGui::GetFont(), clippedText.c_str()) > textAreaWidth)
    {
        const char* ellipsis = "...";
        while (!clippedText.empty() &&
            Draw::Text::GetTextWidth(ImGui::GetFont(), (clippedText + ellipsis).c_str()) > textAreaWidth)
        {
            clippedText.pop_back();
        }
        clippedText += ellipsis;
    }

    float textHeight = Draw::Text::GetTextHeight(ImGui::GetFont(), clippedText.c_str());

    Colors previewColor = buttonHovered
        ? Colors(255, 255, 255, 255)
        : Colors(160, 160, 160, 150);

    Draw::Text::Draw(
        ImGui::GetFont(),
        Vector2D(textAreaLeft, Position.y + (buttonSize.y - textHeight) / 2.0f),
        clippedText.c_str(),
        previewColor,
        false
    );

    if (displayText)
    {
        Draw::Text::Draw(ImGui::GetFont(), Vector2D(Position.x, Position.y - 14), text.c_str(), previewColor, false);
    }



    Draw::Text::Draw(Fonts::WidgetsIcon, iconPos, icon, iconColor, false);

    if (buttonHovered && ImGui::IsMouseClicked(0) && !InputManager::IsInputBlocked(id))
    {
        if (open)
        {
            open = false;
            if (g_openComboId == id)
                g_openComboId = "";
            InputManager::ActivePopup = "";
        }
        else if (g_openComboId.empty())
        {
            open = true;
            g_openComboId = id;
        }
    }

    IsOpened = open;

    if (!open)
        return;

    UI::IsDragging = false;
    InputManager::ActivePopup = id;

    int totalHeight = (optionHeight + spacing) * (int)options.size();
    Vector2D dropdownPos(Position.x, Position.y + buttonSize.y + spacing);

    Draw::Rect::Fill(dropdownPos, Vector2D(width, totalHeight), Colors(30, 30, 30, 255));
    Draw::Rect::Draw(dropdownPos, Vector2D(width, totalHeight), Colors(80, 80, 80, 255));

    int y = dropdownPos.y;
    for (size_t i = 0; i < options.size(); ++i, y += optionHeight + spacing)
    {
        bool hovered =
            mousePos.x >= dropdownPos.x && mousePos.x <= dropdownPos.x + width &&
            mousePos.y >= y && mousePos.y <= y + optionHeight;

        bool selected = std::find(selectedOptions.begin(), selectedOptions.end(), (int)i) != selectedOptions.end();

        if (selected)
            Draw::Rect::Fill(Vector2D(dropdownPos.x + 1, y + 1), Vector2D(width - 2, optionHeight), Colors(60, 60, 60, 100));
        else if (hovered)
            Draw::Rect::Fill(Vector2D(dropdownPos.x + 1, y + 1), Vector2D(width - 2, optionHeight), Colors(40, 40, 40, 100));

        Draw::Text::Draw(
            ImGui::GetFont(),
            Vector2D(dropdownPos.x + 7, y + 3),
            options[i].c_str(),
            selected ? Colors(255, 255, 255, 255) :
            hovered ? Colors(200, 200, 200, 255) :
            Colors(160, 160, 160, 150),
            false
        );

        if (hovered && ImGui::IsMouseClicked(0) && !InputManager::IsInputBlocked(id))
        {
            if (singleSelect)
            {
                selectedOptions = { (int)i };
                open = false;
                if (g_openComboId == id)
                    g_openComboId = "";
                InputManager::ActivePopup = "";
            }
            else
            {
                auto it = std::find(selectedOptions.begin(), selectedOptions.end(), (int)i);
                if (it != selectedOptions.end())
                    selectedOptions.erase(it);
                else
                    selectedOptions.push_back((int)i);
            }
        }
    }
}
