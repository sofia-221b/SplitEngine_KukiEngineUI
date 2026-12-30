#include "GameHUD.h"

#include <algorithm>
#include <imgui.h>
#include <imgui_internal.h>
#include <SDL3/SDL_video.h>
#include <Time/Time.h>
#include <PrintLog/Log.h>

namespace Engine {

	static const char* OPTIONS_ID = "Options###GameOptions";

	void GameHUD::DrawUI(const UIRect& area) {
		
		if (ImGui::IsKeyPressed(ImGuiKey_F1, false)) { 
			optionsOpen = !optionsOpen; 
		}

		optionsCoversCenter = false;
		if (optionsOpen) { 
			DrawOptionsWindow(area); 
		}

		if (!optionsCoversCenter) { 
			DrawCrosshair(area); 
		}

	}

	void GameHUD::DrawOptionsWindow(const UIRect& area) {

		const ImVec2 min(area.pos.x, area.pos.y);
		const ImVec2 max(min.x + area.size.x, min.y + area.size.y);

		if (ImGuiWindow* window = ImGui::FindWindowByName(OPTIONS_ID))
		{
			ImVec2 pos = window->Pos;
			pos.x = std::clamp(pos.x, min.x, std::max(min.x, max.x - window->Size.x));
			pos.y = std::clamp(pos.y, min.y, std::max(min.y, max.y - window->Size.y));
			ImGui::SetNextWindowPos(pos);
		}
		else
		{
			ImGui::SetNextWindowPos({ (min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f }, ImGuiCond_Always, { 0.5f, 0.5f });
		}

		const ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize;

		if (ImGui::Begin(OPTIONS_ID, &optionsOpen, flags))
		{
			int interval = 0;
			SDL_GL_GetSwapInterval(&interval);
			bool vsync = interval != 0;
			if (ImGui::Checkbox("VSync", &vsync)) { 
				SetVSync(vsync); 
			}
			ImGui::Text("FPS: %d", Time::fps);

			const ImVec2 p = ImGui::GetWindowPos();
			const ImVec2 s = ImGui::GetWindowSize();
			const ImVec2 c((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f);
			optionsCoversCenter = c.x >= p.x && c.x <= p.x + s.x && c.y >= p.y && c.y <= p.y + s.y;
		}
		ImGui::End();
	}
	
	void GameHUD::DrawCrosshair(const UIRect& area) const {
		
		const ImVec2 min(area.pos.x, area.pos.y);
		const ImVec2 c(min.x + area.size.x * 0.5f, min.y + area.size.y * 0.5f);
		const float g = crosshairGap, l = crosshairGap + crosshairSize;
		const ImU32 color = IM_COL32(255, 255, 255, 220);

		ImDrawList* draw = ImGui::GetForegroundDrawList();
		draw->PushClipRect(min, { min.x + area.size.x, min.y + area.size.y });
		draw->AddLine({ c.x - l, c.y }, { c.x - g, c.y }, color, crosshairThickness);
		draw->AddLine({ c.x + g, c.y }, { c.x + l, c.y }, color, crosshairThickness);
		draw->AddLine({ c.x, c.y - l }, { c.x, c.y - g }, color, crosshairThickness);
		draw->AddLine({ c.x, c.y + g }, { c.x, c.y + l }, color, crosshairThickness);
		draw->PopClipRect();
	}

	void GameHUD::SetVSync(bool enabled) {
		
		if (!SDL_GL_SetSwapInterval(enabled ? 1 : 0))
		{
			LOG_WARNING("Could not change VSync: ", SDL_GetError());
			return;
		}

		if (!enabled && Time::targetFrameRate > 0)
		{
			cappedFrameRate = Time::targetFrameRate;
			Time::targetFrameRate = 0;
		}
		else if (enabled) { 
			Time::targetFrameRate = cappedFrameRate; 
		}
	}

	void GameHUD::DrawInspectorFields() {
		
		ImGui::DragFloat("Crosshair Size", &crosshairSize, 0.5f, 1.0f, 100.0f);
		ImGui::DragFloat("Crosshair Gap", &crosshairGap, 0.5f, 0.0f, 50.0f);
		ImGui::DragFloat("Crosshair Thickness", &crosshairThickness, 0.1f, 1.0f, 10.0f);
	}
}