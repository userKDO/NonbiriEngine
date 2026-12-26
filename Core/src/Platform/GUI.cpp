#include "Nonbiri/Platform/GUI.hpp"
#include "Nonbiri/Platform/Renderer.hpp"
#include "SDL3/SDL.h"

namespace GUI {
	
	struct Buttons::Button {
		SDL_FRect rect {0.0f, 0.0f, 0.0f, 0.0f};
		bool hovered = false;
		bool pressed = false; 
		bool visible = true;
		std::function<void()> onClick;
	};

	Buttons::Buttons() = default;
	Buttons::~Buttons() = default;
	
	ButtonID Buttons::createButton(float x, float y, float w, float h, std::function<void()> onClick) {
		Button btn;
		btn.rect = SDL_FRect{x, y, w, h};
		btn.onClick = std::move(onClick);
		m_Buttons.push_back(std::move(btn));
		return m_Buttons.size() - 1;
	}
	
	bool Buttons::pointInRect(float x, float y, const Button& btn) const {
		SDL_FPoint p{x, y};
		return SDL_PointInRectFloat(&p, &btn.rect);
	}
	
	void Buttons::handleButtonEvent(const SDL_Event& e) {
		for (auto& btn : m_Buttons) {
			if (!btn.visible) continue;
			
			if (e.type == SDL_EVENT_MOUSE_MOTION) {
				btn.hovered = pointInRect(e.motion.x, e.motion.y, btn);
			}
			else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
				if (pointInRect(e.button.x, e.button.y, btn)) {
					btn.pressed = true;
				}
			}
			else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
				if (btn.pressed && pointInRect(e.button.x, e.button.y, btn)) {
					if (btn.onClick) {
						btn.onClick();
					}
				}
				btn.pressed = false;
			}
		}
	}
	
	void Buttons::render(Nonbiri::Renderer& renderer) const {
		for (const auto& btn : m_Buttons) {
			if (!btn.visible) continue;
		
			Nonbiri::Color color{ 70, 130, 220, 255 };
			if (btn.pressed) {
				color = { 50, 110, 200, 255 };
			} else if (btn.hovered) {
				color = { 90, 155, 245, 255 };
			}
			
			renderer.DrawFilledRect(btn.rect.x, btn.rect.y, btn.rect.w, btn.rect.h, color);
		}
	}
	
	void Buttons::SetPosition(ButtonID id, float x, float y) {
		if (id < m_Buttons.size()) {
			m_Buttons[id].rect.x = x;
			m_Buttons[id].rect.y = y;
		}
	}
	
	void Buttons::SetVisible(ButtonID id, bool visible) {
		if (id < m_Buttons.size()) {
			m_Buttons[id].visible = visible;
		}
	}
	
}
