#include "widgets.h"

void Widgets::DrawForm(Vector2D position, Vector2D size, const char* title)
{
    Colors colors[] = { Colors(0, 0, 0, 255),  Colors(60, 60, 60, 255),Colors(40, 40, 40, 255), Colors(60, 60, 60, 255) };

    for (int i = 0; i < 4; i++)
    {
        Draw::Rect::Draw(Vector2D(position.x + i, position.y + i), Vector2D(size.x - 2 * i, size.y - 2 * i), colors[i]);
        Draw::Rect::Fill(Vector2D(position.x + 4, position.y + 4), Vector2D(size.x - 8, size.y - 8), Colors(20, 20, 20, 255));
    }

	Draw::Line::Draw(Vector2D(position.x + 4, position.y + 23), Vector2D(position.x + size.x - 4, position.y + 23), Colors(60, 60, 60, 255), 1.0f);

	Draw::Text::Draw(ImGui::GetFont(), Vector2D(position.x + 10, position.y + 6), title, Colors(255, 255, 255, 255), false);


	Draw::Text::Draw(ImGui::GetFont(), Vector2D(position.x + size.x - 10 - Draw::Text::GetTextWidth(ImGui::GetFont(), __DATE__), position.y + 6), __DATE__, Colors(255, 255, 255, 255), false);

	Widgets::Dropdown(Vector2D(position.x + 20, position.y + 50), { "assistance","anti aim","visuals","miscellaneous"}, selectedSubtab);

    switch (selectedSubtab)
    {
    case 0:
        Widgets::SubTab(Vector2D(position.x + 188, position.y + 50), "assistance configuration", 368);

        Render::checkboxes.push_back({ "enable", Vector2D(position.x + 176, position.y + 59), &Variables::Assistance::Enable });
        Render::checkboxes.push_back({ "render target", Vector2D(position.x + 176, position.y + 74), &Variables::Assistance::RenderTarget });
        Render::combos.push_back({ "selectedHitboxes", Vector2D(position.x + 194, position.y + 88), { "head", "neck", "chest", "stomach", "pelvis", "legs", "feet" }, &Variables::Assistance::selectedHitboxes, false, &Controls::Combo::Opened::hitboxesCombo, false, true, "hitboxes" });
        Render::checkboxes.push_back({ "multi point", Vector2D(position.x + 176, position.y + 126), &Variables::Assistance::MultiPoint });
        Render::sliders.push_back({ "headScaleValue", Vector2D(position.x + 176, position.y + 138), &Variables::Assistance::HeadScale, 1, 100, true, "head scale %" });
        Render::sliders.push_back({ "bodyScaleValue", Vector2D(position.x + 176, position.y + 172), &Variables::Assistance::BodyScale, 1, 100, true, "body scale %" });
        Render::checkboxes.push_back({ "visualize points", Vector2D(position.x + 176, position.y + 206), &Variables::Assistance::VisualizePoints });

        Render::checkboxes.push_back({ "silent aim", Vector2D(position.x + 176, position.y + 221), &Variables::Assistance::SilentAim });
        Render::checkboxes.push_back({ "auto shoot", Vector2D(position.x + 176, position.y + 236), &Variables::Assistance::AutoShoot });
        Render::checkboxes.push_back({ "hit chance", Vector2D(position.x + 176, position.y + 251), &Variables::Assistance::HitChance });
        Render::sliders.push_back({ "hitchanceValue", Vector2D(position.x + 176, position.y + 263), &Variables::Assistance::HitchanceValue, 1, 100, true, "minimum hit chance" });
        Render::sliders.push_back({ "minimumdamageValue", Vector2D(position.x + 176, position.y + 298), &Variables::Assistance::MinimumDamage, 1, 150, true, "minimum damage" });
        Render::checkboxes.push_back({ "auto stop", Vector2D(position.x + 176, position.y + 332), &Variables::Assistance::AutoStop });
        Render::checkboxes.push_back({ "auto zoom", Vector2D(position.x + 176, position.y + 347), &Variables::Assistance::AutoZoom });
        Render::combos.push_back({ "spreadAbuse", Vector2D(position.x + 194, position.y + 362), { "default","seeded","no spread"}, &Variables::Assistance::selectedSpread, true, &Controls::Combo::Opened::spreadAbuseCombo, false, true, "spread abuse"});

        break;


    case 1:
        Widgets::SubTab(Vector2D(position.x + 188, position.y + 50), "anti aim configuration", 368);

        Render::checkboxes.push_back({ "enable", Vector2D(position.x + 176, position.y + 59), &Variables::AntiAim::Enable });

        break;

    case 2:
        Widgets::SubTab(Vector2D(position.x + 188, position.y + 50), "visuals configuration", 368);

        Render::checkboxes.push_back({ "enable", Vector2D(position.x + 176, position.y + 59), &Variables::Visuals::Enable });
        Render::checkboxes.push_back({ "bounding box", Vector2D(position.x + 176, position.y + 74), &Variables::Visuals::BoundingBox });
        Render::checkboxes.push_back({ "name", Vector2D(position.x + 176, position.y + 89), &Variables::Visuals::Name });
        Render::checkboxes.push_back({ "health bar", Vector2D(position.x + 176, position.y + 104), &Variables::Visuals::Health });
        Render::checkboxes.push_back({ "weapon text", Vector2D(position.x + 176, position.y + 119), &Variables::Visuals::WeaponText });
        Render::checkboxes.push_back({ "skeleton", Vector2D(position.x + 176, position.y + 134), &Variables::Visuals::Skeleton });
        break;
    case 3:
        Widgets::SubTab(Vector2D(position.x + 188, position.y + 50), "miscellaneous configuration", 368);
        
        Render::checkboxes.push_back({ "bunny hop",Vector2D(position.x + 176, position.y + 59) , &Variables::Miscellaneous::BunnyHop });
        Render::checkboxes.push_back({ "quick stop",Vector2D(position.x + 176, position.y + 74), &Variables::Miscellaneous::FastStop });

        break;
    
    default:
        break;
    }
}

void Widgets::Dropdown(Vector2D Position, const std::vector<std::string>& options, int& selectedSubtab)
{
    int optionHeight = 21;
    int spacing = 3;
    int x = Position.x;

    int rectX = x - 9;
    int rectW = 150;

    int startY = Position.y - 19;
    int optionY = startY + 1;

    Draw::Rect::Draw(Vector2D(rectX, startY), Vector2D(rectW, 368), Colors(40, 40, 40, 255));

    for (size_t i = 0; i < options.size(); ++i)
    {
        const std::string& option = options[i];

        bool isSelected = (selectedSubtab == (int)i);

        Colors bgColor = isSelected ? Colors(65, 65, 65, 100) : Colors(40, 40, 40, 100);
        Draw::Rect::Fill(Vector2D(rectX + 1, optionY), Vector2D(rectW - 2, optionHeight), bgColor);

        ImVec2 mousePos = ImGui::GetIO().MousePos;

        bool hovered =  mousePos.x >= rectX && mousePos.x <= rectX + rectW && mousePos.y >= optionY && mousePos.y <= optionY + optionHeight;

        Colors textColor = isSelected ? Colors(255, 255, 255, 255) : (hovered ? Colors(200, 200, 200, 255) : Colors(160, 160, 160, 150));

        Draw::Text::Draw(ImGui::GetFont(), Vector2D(x - 2, optionY + 3), option.c_str(), textColor, false);

        if (mousePos.x >= rectX && mousePos.x <= rectX + rectW && mousePos.y >= optionY && mousePos.y <= optionY + optionHeight && ImGui::IsMouseClicked(0))
        {
            selectedSubtab = (int)i;
        }

        if (isSelected)
        {
            Draw::Line::Draw(Vector2D(rectX, optionY), Vector2D(rectX, optionY + optionHeight), Colors(87, 121, 153, 150), 1.0f);
        }

        optionY += optionHeight + spacing;
    }
}

void Widgets::SubTab(Vector2D Position, const std::string subTabName, int height)
{
    Draw::Rect::Draw(Vector2D(Position.x - 20, Position.y - 19), Vector2D(221, height), Colors(40, 40, 40, 255));

    Draw::Rect::Draw(Vector2D(Position.x - 20, Position.y - 19), Vector2D(221, 21), Colors(40, 40, 40, 255));

    Draw::Rect::Fill(Vector2D(Position.x - 19, Position.y - 18), Vector2D(219, 19), Colors(30, 30, 30, 255));

    Draw::Text::Draw(ImGui::GetFont(), Vector2D(Position.x - 13, Position.y - 16), subTabName.c_str(), Colors(255, 255, 255, 255), false);
}

void Widgets::Render::ClearWidgets()
{
    Render::checkboxes.clear();
    Render::combos.clear();
    Render::sliders.clear();
}

void Widgets::Render::DrawWidgets()
{
    Render::DrawCheckboxes(Render::checkboxes);
    Render::DrawSliders(Render::sliders);
    Render::DrawCombos(Render::combos);
}

void Widgets::Render::DrawCheckboxes(std::vector<Checkboxes>& checkboxes)
{
    for (auto& checkbox : checkboxes)
    {
        Controls::CheckBox::Draw(checkbox.position, checkbox.id, *(checkbox.value));
    }
}

void Widgets::Render::DrawCombos(std::vector<Combos>& combos)
{
    for (auto item = combos.rbegin(); item != combos.rend(); ++item)
    {
        auto& combo = *item;

        Controls::Combo::Draw(combo.id, combo.position, combo.options, *(combo.selectedOptions), combo.singleSelect, *(combo.isOpened), combo.shouldHide, combo.drawText, combo.label);
    }
}

void Widgets::Render::DrawSliders(std::vector<Sliders>& sliders)
{
    for (auto& item : sliders)
    {
        Controls::Slider::Draw(item.id, item.position, *(item.value), item.min, item.max, item.showCaption, item.caption);
    }
}
