//REMOVE THIS .H ONCE THE REAL UI ELEMENTS EXISTS
#pragma once

#include <PrintLog/Log.h>
#include "UIElement.h"

namespace Engine
{
	class TestButton : public UIElement
	{
	public:
		void DrawUI(const UIRect& rect) override
		{
			ImGui::SetCursorScreenPos({ rect.pos.x, rect.pos.y });
			if (ImGui::Button("Test", { rect.size.x, rect.size.y })) LOG("Button clicked");
		}
	};

	inline void to_json(json& j, const TestButton& b) { j = json{ {"rectTransform", b.rectTransform} }; }
	inline void from_json(const json& j, TestButton& b) { j.at("rectTransform").get_to(b.rectTransform); }
}