#include "Menu.hpp"

#include "core/commands/Commands.hpp"
#include "core/frontend/manager/UIManager.hpp"
#include "core/frontend/manager/Theme.hpp"
#include "core/renderer/Renderer.hpp"
#include "game/backend/FiberPool.hpp"
#include "game/backend/ScriptMgr.hpp"
#include "game/frontend/fonts/Fonts.hpp"
#include "game/pointers/Pointers.hpp"
#include "submenus/Debug.hpp"
#include "submenus/Network.hpp"
#include "submenus/Players.hpp"
#include "submenus/Self.hpp"
#include "submenus/Settings.hpp"
#include "submenus/Teleport.hpp"
#include "submenus/World.hpp"
#include "submenus/Recovery.hpp"

namespace YimMenu
{
	void Menu::Init()
	{
		// Arguably the only place this file should be edited at for more menus
		UIManager::AddSubmenu(std::make_shared<Submenus::Self>());
		UIManager::AddSubmenu(std::make_shared<Submenus::Teleport>());
		UIManager::AddSubmenu(std::make_shared<Submenus::Network>());
		UIManager::AddSubmenu(std::make_shared<Submenus::Players>());
		UIManager::AddSubmenu(std::make_shared<Submenus::World>());
		UIManager::AddSubmenu(std::make_shared<Submenus::Recovery>());
		UIManager::AddSubmenu(std::make_shared<Submenus::Settings>());
		UIManager::AddSubmenu(std::make_shared<Submenus::Debug>());

		Renderer::AddRendererCallBack(
		    [&] {
			    if (!GUI::IsOpen())
				    return;

			    ImGui::PushFont(Menu::Font::g_DefaultFont);
			    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImU32(ImColor(10, 9, 11)));
			    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 14));

			    // Think this add HTML&PHP with no CSS. Lol just for testing.
			    ImGui::SetNextWindowSize(ImVec2((*Pointers.ScreenResX / 2.5), (*Pointers.ScreenResY / 2.5)), ImGuiCond_Once);
			    if (ImGui::Begin("NoteWare##main", nullptr, ImGuiWindowFlags_NoDecoration))
			    {
				    //ImGui::BeginDisabled(*Pointers.IsSessionStarted);
				    if (ImGui::Button("Unload", ImVec2(120, 0)))
				    {
					    if (ScriptMgr::CanTick())
					    {
						    FiberPool::Push([] {
							    Commands::Shutdown();
							    g_Running = false;
						    });
					    }
					    else
					    {
						    g_Running = false;
					    }
				    }
				    //ImGui::EndDisabled();

				    UIManager::Draw();

				    ImGui::End();
			    }

			    ImGui::PopStyleVar();
			    ImGui::PopStyleColor();
			    ImGui::PopFont();
		    },
		    -1);
	}

	void Menu::SetupStyle()
	{
		ImGuiStyle& style = ImGui::GetStyle();
		auto& c           = style.Colors;
		const ImVec4 accent = Theme::Accent, accentHover = Theme::AccentHover, accentDim = Theme::AccentDim;

		c[ImGuiCol_Text]                 = ImVec4(0.94f, 0.93f, 0.96f, 1.00f);
		c[ImGuiCol_TextDisabled]         = ImVec4(0.45f, 0.43f, 0.49f, 1.00f);
		c[ImGuiCol_WindowBg]             = ImVec4(0.040f, 0.036f, 0.044f, 1.00f);
		c[ImGuiCol_ChildBg]              = ImVec4(0.075f, 0.068f, 0.082f, 1.00f);
		c[ImGuiCol_PopupBg]              = ImVec4(0.060f, 0.055f, 0.068f, 1.00f);
		c[ImGuiCol_Border]               = ImVec4(0.17f, 0.15f, 0.20f, 0.60f);
		c[ImGuiCol_BorderShadow]         = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
		c[ImGuiCol_FrameBg]              = ImVec4(0.115f, 0.105f, 0.130f, 1.00f);
		c[ImGuiCol_FrameBgHovered]       = ImVec4(0.160f, 0.140f, 0.190f, 1.00f);
		c[ImGuiCol_FrameBgActive]        = accentDim;
		c[ImGuiCol_TitleBg]              = ImVec4(0.040f, 0.036f, 0.044f, 1.00f);
		c[ImGuiCol_TitleBgActive]        = ImVec4(0.040f, 0.036f, 0.044f, 1.00f);
		c[ImGuiCol_TitleBgCollapsed]     = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
		c[ImGuiCol_MenuBarBg]            = ImVec4(0.075f, 0.068f, 0.082f, 1.00f);
		c[ImGuiCol_ScrollbarBg]          = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
		c[ImGuiCol_ScrollbarGrab]        = ImVec4(0.25f, 0.20f, 0.35f, 1.00f);
		c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38f, 0.26f, 0.58f, 1.00f);
		c[ImGuiCol_ScrollbarGrabActive]  = accent;
		c[ImGuiCol_CheckMark]            = accentHover;
		c[ImGuiCol_SliderGrab]           = accent;
		c[ImGuiCol_SliderGrabActive]     = accentHover;
		// Note: toggles use ImGuiCol_Button for their "on" color
		c[ImGuiCol_Button]               = ImVec4(0.42f, 0.20f, 0.72f, 1.00f);
		c[ImGuiCol_ButtonHovered]        = accent;
		c[ImGuiCol_ButtonActive]         = accentHover;
		c[ImGuiCol_Header]               = ImVec4(0.56f, 0.27f, 0.96f, 0.85f);
		c[ImGuiCol_HeaderHovered]        = ImVec4(0.56f, 0.27f, 0.96f, 0.55f);
		c[ImGuiCol_HeaderActive]         = accentHover;
		c[ImGuiCol_Separator]            = c[ImGuiCol_Border];
		c[ImGuiCol_SeparatorHovered]     = accent;
		c[ImGuiCol_SeparatorActive]      = accentHover;
		c[ImGuiCol_ResizeGrip]           = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
		c[ImGuiCol_ResizeGripHovered]    = ImVec4(0.56f, 0.27f, 0.96f, 0.67f);
		c[ImGuiCol_ResizeGripActive]     = accent;
		c[ImGuiCol_Tab]                  = Theme::TabIdle;
		c[ImGuiCol_TabHovered]           = accent;
		c[ImGuiCol_TabActive]            = accent;
		c[ImGuiCol_TabUnfocused]         = Theme::TabIdle;
		c[ImGuiCol_TabUnfocusedActive]   = accentDim;
		c[ImGuiCol_PlotLines]            = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
		c[ImGuiCol_PlotLinesHovered]     = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
		c[ImGuiCol_PlotHistogram]        = accent;
		c[ImGuiCol_PlotHistogramHovered] = accentHover;
		c[ImGuiCol_TextSelectedBg]       = ImVec4(0.56f, 0.27f, 0.96f, 0.35f);
		c[ImGuiCol_DragDropTarget]       = accentHover;
		c[ImGuiCol_NavHighlight]         = accent;
		c[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
		c[ImGuiCol_NavWindowingDimBg]    = ImVec4(0.00f, 0.00f, 0.00f, 0.35f);
		c[ImGuiCol_ModalWindowDimBg]     = ImVec4(0.00f, 0.00f, 0.00f, 0.55f);

		style.WindowRounding    = 12.0f;
		style.ChildRounding     = 10.0f;
		style.FrameRounding     = 6.0f;
		style.GrabRounding      = 6.0f;
		style.PopupRounding     = 8.0f;
		style.ScrollbarRounding = 8.0f;
		style.TabRounding       = 6.0f;
		style.WindowBorderSize  = 0.0f;
		style.ChildBorderSize   = 1.0f;
		style.FrameBorderSize   = 0.0f;
		style.FramePadding      = ImVec2(10.0f, 6.0f);
		style.ItemSpacing       = ImVec2(10.0f, 9.0f);
		style.ScrollbarSize     = 10.0f;
	}

	void Menu::SetupFonts()
	{
		auto& IO = ImGui::GetIO();
		ImFontConfig FontCfg{};
		FontCfg.FontDataOwnedByAtlas = false;

		Menu::Font::g_DefaultFont = IO.Fonts->AddFontFromMemoryTTF(const_cast<std::uint8_t*>(Fonts::MainFont), sizeof(Fonts::MainFont), Menu::Font::g_DefaultFontSize, &FontCfg);
		Menu::Font::g_OptionsFont = IO.Fonts->AddFontFromMemoryTTF(const_cast<std::uint8_t*>(Fonts::MainFont), sizeof(Fonts::MainFont), Menu::Font::g_OptionsFontSize, &FontCfg);
		Menu::Font::g_ChildTitleFont = IO.Fonts->AddFontFromMemoryTTF(const_cast<std::uint8_t*>(Fonts::MainFont), sizeof(Fonts::MainFont), Menu::Font::g_ChildTitleFontSize, &FontCfg);
		Menu::Font::g_ChatFont = IO.Fonts->AddFontFromMemoryTTF(const_cast<std::uint8_t*>(Fonts::MainFont), sizeof(Fonts::MainFont), Menu::Font::g_ChatFontSize, &FontCfg);
		Menu::Font::g_OverlayFont = IO.Fonts->AddFontFromMemoryTTF(const_cast<std::uint8_t*>(Fonts::MainFont), sizeof(Fonts::MainFont), Menu::Font::g_OverlayFontSize, &FontCfg);
		UIManager::SetOptionsFont(Menu::Font::g_OptionsFont);
	}
}
