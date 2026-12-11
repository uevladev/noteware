#include "UIManager.hpp"
#include "Theme.hpp"

namespace YimMenu
{
	void UIManager::AddSubmenuImpl(const std::shared_ptr<Submenu>&& submenu)
	{
		if (!m_ActiveSubmenu)
			m_ActiveSubmenu = submenu;

		m_Submenus.push_back(std::move(submenu));
	}

	void UIManager::SetActiveSubmenuImpl(const std::shared_ptr<Submenu> Submenu)
	{
		m_ActiveSubmenu = Submenu;
	}

	void UIManager::DrawImpl()
	{
		auto pos = ImGui::GetCursorPos();

		if (ImGui::BeginChild("##submenus", ImVec2(120, ImGui::GetContentRegionAvail().y - 20), true))
		{
			ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 6));
			ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0, 0, 0, 0));
			ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0, 0, 0, 0));
			ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0, 0, 0, 0));
			for (auto& submenu : m_Submenus)
			{
				const bool active = (submenu == m_ActiveSubmenu);
				const float h     = ImGui::GetTextLineHeight() + 14.0f;
				const ImVec2 p    = ImGui::GetCursorScreenPos();
				const ImVec2 size(ImGui::GetContentRegionAvail().x, h);
				const bool hovered = ImGui::IsMouseHoveringRect(p, ImVec2(p.x + size.x, p.y + size.y));

				ImVec4 bg = active ? Theme::Accent : (hovered ? Theme::AccentDim : ImVec4(0, 0, 0, 0));
				ImGui::GetWindowDrawList()->AddRectFilled(p, ImVec2(p.x + size.x, p.y + size.y), ImGui::ColorConvertFloat4ToU32(bg), 8.0f);

				std::string id = "##" + submenu->m_Name;
				if (ImGui::Selectable(id.c_str(), active, 0, size))
				{
					SetActiveSubmenu(submenu);
				}

				const ImVec2 ts = ImGui::CalcTextSize(submenu->m_Name.c_str());
				ImGui::GetWindowDrawList()->AddText(ImVec2(p.x + 14.0f, p.y + (h - ts.y) * 0.5f), ImGui::GetColorU32(ImGuiCol_Text, active ? 1.0f : 0.8f), submenu->m_Name.c_str());
			}
			ImGui::PopStyleColor(3);
			ImGui::PopStyleVar();
		}
		ImGui::EndChild();
		
		ImGui::TextColored(Theme::Accent, "NoteWare");

		pos.y -= 28;
		ImGui::SetCursorPos(ImVec2(pos.x + 130, pos.y));

		if (ImGui::BeginChild("##minisubmenus", ImVec2(0, 50), true, ImGuiWindowFlags_NoScrollbar))
		{
			if (m_ActiveSubmenu)
				m_ActiveSubmenu->DrawCategorySelectors();
		}
		ImGui::EndChild();

		ImGui::SetCursorPos(ImVec2(pos.x + 130, pos.y + 60));

		if (ImGui::BeginChild("##options", ImVec2(0, 0), true))
		{
			if (m_OptionsFont)
				ImGui::PushFont(m_OptionsFont);

			if (m_ActiveSubmenu)
				m_ActiveSubmenu->Draw();

			if (m_OptionsFont)
				ImGui::PopFont();
		}

		ImGui::EndChild();
	}

	std::shared_ptr<Submenu> UIManager::GetActiveSubmenuImpl()
	{
		if (m_ActiveSubmenu)
		{
			return m_ActiveSubmenu;
		}

		return nullptr;
	}

	std::shared_ptr<Category> UIManager::GetActiveCategoryImpl()
	{
		if (m_ActiveSubmenu)
		{
			return m_ActiveSubmenu->GetActiveCategory();
		}

		return nullptr;
	}
}
