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
		static void Draw(const std::string& id, Vector2D Position, int& value, int min, int max, bool showCaption = false, const std::string& caption = "default");
	};

	class Combo {
	public:
		static void Draw(const std::string& id, Vector2D Position, const std::vector<std::string>& options, std::vector<int>& selectedOptions, bool singleSelect, bool& IsOpened, bool shouldHide, bool displayText = false, std::string text = "");

		class Opened {
		public:
			static inline bool hitboxesCombo = false;
			static inline bool spreadAbuseCombo = false;

		};
	};
};