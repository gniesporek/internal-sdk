#pragma once

#include "ui.h"

#include "controls/controls.h"
#include "controls/variables.h"

class Widgets
{
public:
	static void DrawForm(Vector2D position, Vector2D size, const char* title);
	static void Dropdown(Vector2D position, const std::vector<std::string>& options, int& selectedSubtab);
	static void SubTab(Vector2D Position, const std::string subTabName, int height);


	class Render {
	public:
		struct Combos {
			std::string id;
			Vector2D position;
			std::vector<std::string> options;
			std::vector<int>* selectedOptions;
			bool singleSelect;
			bool* isOpened;
			bool shouldHide;
			bool drawText;
			std::string label;
		};

		struct Checkboxes {
			std::string id;
			Vector2D position;
			bool* value;
		};

		struct Sliders {
			std::string id;
			Vector2D position;
			int* value;
			int min;
			int max;
			bool showCaption = false;
			std::string caption;
		};

		static inline std::vector<Checkboxes> checkboxes;
		static inline std::vector<Combos> combos;
		static inline std::vector<Sliders> sliders;

		static void DrawCheckboxes(std::vector<Checkboxes>& checkboxes);
		static void DrawCombos(std::vector<Combos>& combos);
		static void DrawSliders(std::vector<Sliders>& sliders);


		static void ClearWidgets();
		static void DrawWidgets();
	};

private:
	static inline int selectedSubtab = 0;

};