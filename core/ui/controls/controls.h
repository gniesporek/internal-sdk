#pragma once
#include "../widgets.h"

#include "../input_manager.h"

class Controls {
public:

	class CheckBox {
	public:
		static void Draw(Vector2D Position, const std::string& label, bool& value);
	};

	class Slider {
	public:
		static void Draw(const std::string& id, Vector2D Position, int& value, int min, int max, bool shouldHide);
	};

};