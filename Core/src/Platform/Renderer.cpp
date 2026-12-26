#include "Nonbiri/Platform/Renderer.hpp"
#include <SDL3/SDL.h>
#include <stdexcept>

namespace Nonbiri {
	
	Renderer::Renderer(Window& window)
		: m_Renderer(window.GetNativeRenderer()) {
			if (!m_Renderer) {
				throw std::runtime_error("Renderer initialized with null SDL_Render");
			}
		}
		
	void Renderer::BeginFrame(const Color& clearColor) {
		SDL_SetRenderDrawColor(m_Renderer, clearColor.r, clearColor.g, clearColor.b, clearColor.a);
		SDL_RenderClear(m_Renderer);
	}
	
	void Renderer::EndFrame() {
		SDL_RenderPresent(m_Renderer);
	}
	
	void Renderer::DrawFilledRect(float x, float y, float w, float h, const Color& color) {
		SDL_FRect rect{ x, y, w, h };
		SDL_SetRenderDrawColor(m_Renderer, color.r, color.g, color.b, color.a);
		SDL_RenderFillRect(m_Renderer, &rect);
	}
}

