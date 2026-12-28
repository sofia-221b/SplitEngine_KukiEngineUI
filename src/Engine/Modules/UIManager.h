#pragma once

#include <memory>
#include <utility>
#include <vector>
#include "Module.h"
#include <Components/Canvas.h>

namespace Engine
{
	class UIManager : public Module
	{
	public:
		static UIManager& Get() { return *Instance; }

		UIManager() { Instance = this; }
		~UIManager() {
			if (Instance == this) {
				Instance = nullptr;

			}
		}

		void Draw(const UIRect& area) const;
		bool BlocksGameInput() const;

	private:
		std::vector<std::shared_ptr<Canvas>> GetCanvases() const;
		inline static UIManager* Instance = nullptr;
	};
}