#include "UIManager.h"
#include <algorithm>
#include <Scene/SceneManager.h>

namespace Engine
{
	std::vector<std::shared_ptr<Canvas>> UIManager::GetCanvases() const
	{
		const auto scene = SceneManager::GetActiveScene();
		if (!scene) return {};
		return scene->FindAnyObjectsByType<Canvas>();
	}

	void UIManager::Draw(const UIRect& area) const
	{
		auto canvases = GetCanvases();
		std::sort(canvases.begin(), canvases.end(), [](const auto& a, const auto& b) {
			return a->sortingOrder < b->sortingOrder;
			}
		);
		for (const auto& canvas : canvases) {
			canvas->Draw(area);
		}
	}

	bool UIManager::BlocksGameInput() const
	{
		const auto canvases = GetCanvases();
		return std::any_of(canvases.begin(), canvases.end(), [](const auto& canvas) {
			return canvas->blocksGameInput;
			}
		);
	}
}