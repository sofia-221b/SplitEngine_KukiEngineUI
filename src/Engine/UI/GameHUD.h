#pragma once

#include "UIElement.h"

namespace Engine
{
	class GameHUD : public UIElement
	{
	public:
		//UIRect ComputeRect(const UIRect& canvas) const override { return canvas; }
		void DrawUI(const UIRect& area) override;
		void DrawInspectorFields() override;

		float crosshairSize = 10.0f;
		float crosshairGap = 4.0f;
		float crosshairThickness = 2.0f;

	private:
		void DrawOptionsWindow(const UIRect& area);
		void DrawCrosshair(const UIRect& area) const;
		void SetVSync(bool enabled);

		bool optionsOpen = false;
		bool optionsCoversCenter = false;
		int cappedFrameRate = 60;
	};

	inline void to_json(json& j, const GameHUD& h)
	{
		j = json
		{ 
			{"size", h.crosshairSize}, 
			{"gap", h.crosshairGap}, 
			{"thickness", h.crosshairThickness} 
		};
	}

	inline void from_json(const json& j, GameHUD& h)
	{
		h.crosshairSize = j.value("size", 10.0f);
		h.crosshairGap = j.value("gap", 4.0f);
		h.crosshairThickness = j.value("thickness", 2.0f);
	}
}