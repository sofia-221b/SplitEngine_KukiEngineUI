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
		void Draw(const UIRect& area) const;
		bool BlocksGameInput() const;

	private:
		std::vector<std::shared_ptr<Canvas>> GetCanvases() const;
	};
}