#pragma once
#include "imgui.h"

// UI-only palette shared by the menu frontend (black + purple)
namespace YimMenu::Theme
{
	inline const ImVec4 Accent       = ImVec4(0.56f, 0.27f, 0.96f, 1.00f);
	inline const ImVec4 AccentHover  = ImVec4(0.66f, 0.38f, 1.00f, 1.00f);
	inline const ImVec4 AccentDim    = ImVec4(0.22f, 0.12f, 0.36f, 1.00f);
	inline const ImVec4 TabIdle      = ImVec4(0.105f, 0.095f, 0.115f, 1.00f);
	inline const ImVec4 TextDim      = ImVec4(0.62f, 0.60f, 0.67f, 1.00f);
}
