#include "Nonbiri/Platform/Window.hpp"
#include <SDL3/SDL.h>
#include <stdexcept>

namespace Nonbiri {
	
	Window::Window(const WindowProps& props) : m_Data(props) {
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			throw std::runtime_error(std::string("Failed to initialize SDL: ") + SDL_GetError());
		}
		
		m_Window = SDL_CreateWindow(
			m_Data.Title.c_str(),
			static_cast<int>(m_Data.Width),
			static_cast<int>(m_Data.Height),
			SDL_WINDOW_RESIZABLE
		);
	
		m_Renderer = SDL_CreateRenderer(m_Window, nullptr);
		if (!m_Renderer) {
			SDL_DestroyWindow(m_Window);
			SDL_Quit();
			throw std::runtime_error(std::string("Failed to create SDL Renderer: ") + SDL_GetError());
		}
	
		if (!m_Window) {
			SDL_Quit();
			throw std::runtime_error(std::string("Failed to create SDL Window: ") + SDL_GetError());
		}
	}
	
	Window::~Window() {
		if (m_Renderer) {
			SDL_DestroyRenderer(m_Renderer);
		}
		
		if (m_Window) {
			SDL_DestroyWindow(m_Window);
		}
		SDL_Quit();
	}
	
	
}
