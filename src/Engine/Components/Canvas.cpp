#include "Canvas.h"

#include <Component/ComponentRegistry.h>
#include <GameObject/GameObject.h>
#include <imgui.h>
#include <UI/TestButton.h>

namespace Engine
{
	REGISTER_COMPONENT_WITH_NAME(Canvas, Canvas);
	REGISTER_COMPONENT(TestButton);

	void Canvas::Canvas::Draw(const UIRect& area) const
	{
		if (const auto go = GetGameObject()) {
			DrawHierarchy(go, area);
		}
	}

	void Canvas::Canvas::DrawInspectorFields()
	{
		ImGui::DragInt("Sorting Order", &sortingOrder);
		ImGui::Checkbox("Blocks Game Input", &blocksGameInput);
	}

	void Canvas::Canvas::DrawHierarchy(const std::shared_ptr<GameObject>& go, const UIRect& area)
	{
		if (!go->IsActive()) return;

		for (const auto& [id, component] : go->GetComponents()) {
			const auto element = std::dynamic_pointer_cast<UIElement>(component);
			if (!element || !element->IsActive()) continue;

			ImGui::PushID(element.get());
			element->DrawUI(element->rectTransform.GetRect(area));
			ImGui::PopID();
		}
		for (const auto& [id, child] : go->GetChildren()) {
			DrawHierarchy(child, area);
		}
	}
}