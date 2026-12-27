#pragma once

#include <memory>
#include <UI/UIElement.h>

namespace Engine
{
	class GameObject;

	class Canvas : public Component
	{
	public:
		void Draw(const UIRect& area) const;
		void DrawInspectorFields() override;

		int sortingOrder = 0;
		bool blocksGameInput = false;

	private:
		static void DrawHierarchy(const std::shared_ptr<GameObject>& go, const UIRect& area);
	};

	inline void to_json(json& j, const Canvas& canvas)
	{
		j = json{ {"sortingOrder", canvas.sortingOrder}, {"blocksGameInput", canvas.blocksGameInput} };
	}

	inline void from_json(const json& j, Canvas& canvas)
	{
		canvas.sortingOrder = j.value("soritngOrder", 0);
		canvas.blocksGameInput = j.value("blocksGameInput", false);
	}
}