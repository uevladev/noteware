#include "Submenu.hpp"
#include "Theme.hpp"

namespace YimMenu
{
	void Submenu::SetActiveCategory(const std::shared_ptr<Category> category)
	{
		m_ActiveCategory = category;
	}

	void Submenu::AddCategory(std::shared_ptr<Category>&& category)
	{
		if (!m_ActiveCategory)
			m_ActiveCategory = category;

		m_Categories.push_back(std::move(category));
	}

	void Submenu::DrawCategorySelectors()
	{
		for (auto& category : m_Categories)
		{
			if (category)
			{
				auto active = category == GetActiveCategory();

				if (active)
				{
					ImGui::PushStyleColor(ImGuiCol_Button, Theme::Accent);
					ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Theme::AccentHover);
					ImGui::PushStyleColor(ImGuiCol_ButtonActive, Theme::AccentHover);
				}
				else
				{
					ImGui::PushStyleColor(ImGuiCol_Button, Theme::TabIdle);
					ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Theme::AccentDim);
					ImGui::PushStyleColor(ImGuiCol_ButtonActive, Theme::Accent);
					ImGui::PushStyleColor(ImGuiCol_Text, Theme::TextDim);
				}

				if (ImGui::Button(category->m_Name.data(), ImVec2(category->GetLength(), 35)))
				{
					SetActiveCategory(category);
				}

				ImGui::PopStyleColor(active ? 3 : 4);

				if (m_Categories.back() != category)
					ImGui::SameLine();
			}
		}
	}

	void Submenu::Draw()
	{
		if (m_ActiveCategory)
		{
			m_ActiveCategory->Draw();
		}
	}
}