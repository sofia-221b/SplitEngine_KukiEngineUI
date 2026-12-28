#pragma once

#include <imgui.h>
#include <Math/Vector2.h>
#include <Component/Component.h>
#include <Utility/Json.h>

namespace Engine
{
	struct UIRect
	{
		Vector2 pos;
		Vector2 size;
	};

	struct RectTransform
	{
		Vector2 anchor{ 0.5f, 0.5f };
		Vector2 pivot{ 0.5f, 0.5f };
		Vector2 position{ 0.0f, 0.0f };
		Vector2 size{ 200.0f, 40.0f };

		UIRect GetRect(const UIRect& canvas) const
		{
			return{ Vector2(canvas.pos.x + canvas.size.x * anchor.x + position.x - size.x * pivot.x,
							canvas.pos.y + canvas.size.y * anchor.y + position.y - size.y * pivot.y), size };
		}
	};

	class UIElement : public Component
	{
	public:
		virtual void DrawUI(const UIRect& rect) = 0;

		void DrawInspectorFields() override
		{
			ImGui::DragFloat2("Anchor", &rectTransform.anchor.x, 0.01f, 0.0f, 1.0f);
			ImGui::DragFloat2("Pivot", &rectTransform.pivot.x, 0.01f, 0.0f, 1.0f);
			ImGui::DragFloat2("Position", &rectTransform.position.x);
			ImGui::DragFloat2("Size", &rectTransform.pivot.x, 1.0f, 0.0f, 10000.0f);
		}

		RectTransform rectTransform;
	};

	inline void to_json(json& j, const RectTransform& r)
	{
		j = json
		{
			{"anchor", {r.anchor.x, r.anchor.y}},
			{"pivot", {r.pivot.x, r.pivot.y}},
			{"position", {r.position.x, r.position.y}},
			{"size", {r.size.x, r.size.y}},
		};
	}

	inline void from_json(const json& j, RectTransform& r)
	{
		const auto read = [&j](const char* key) { return Vector2(j.at(key).at(0).get<float>(), j.at(key).at(1).get<float>()); };
		r.anchor = read("anchor");
		r.pivot = read("pivot");
		r.position = read("position");
		r.size = read("size");
	}
}